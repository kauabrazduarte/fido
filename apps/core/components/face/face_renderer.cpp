#include "fido/face_renderer.hpp"

#include <algorithm>
#include <cmath>

namespace fido {
namespace {

constexpr std::uint32_t background = 0xFF100B18;
constexpr std::uint32_t amber = 0xFFFFAE65;
constexpr std::uint32_t pink = 0xFFFF769C;
constexpr float pi = 3.14159265F;

template <typename Shape>
void draw(std::uint32_t* pixels, int center_x, int center_y, float rx, float ry,
          std::uint32_t color, Shape inside) {
    if (ry <= 0.0F) return;
    const int left = std::max(0, center_x - static_cast<int>(2 * rx));
    const int right = std::min(FaceRenderer::width, center_x + static_cast<int>(2 * rx));
    const int top = std::max(0, center_y - static_cast<int>(2 * ry));
    const int bottom = std::min(FaceRenderer::height, center_y + static_cast<int>(2 * ry));
    for (int y = top; y < bottom; ++y) {
        for (int x = left; x < right; ++x) {
            unsigned samples = 0;
            for (float oy : {0.25F, 0.75F}) {
                for (float ox : {0.25F, 0.75F}) {
                    samples += inside((x + ox - center_x) / rx, (y + oy - center_y) / ry);
                }
            }
            if (!samples) continue;
            auto& pixel = pixels[y * FaceRenderer::width + x];
            std::uint32_t mixed = 0xFF000000;
            for (unsigned shift : {0U, 8U, 16U}) {
                const unsigned base = (pixel >> shift) & 255U;
                const unsigned target = (color >> shift) & 255U;
                mixed |= ((base * (4U - samples) + target * samples) / 4U) << shift;
            }
            pixel = mixed;
        }
    }
}

void draw_eye(std::uint32_t* pixels, Eye eye, int x, float side, std::uint32_t time_ms, float transition) {
    const float breath = std::sin(2 * pi * (time_ms % 1700) / 1700.0F);
    const float phase = static_cast<float>(time_ms % 1600);
    const float blink = std::max(0.0F, 1.0F - std::abs(phase - 550.0F) / 105.0F);
    const float closure = blink * blink * (3.0F - 2.0F * blink);
    const float height = eye == Eye::Blink ? 24.0F - 21.0F * closure : 24.0F + breath;
    const float width = eye == Eye::Heart ? 24.0F + 1.4F * breath : 24.0F;

    draw(pixels, x, 100, width, height * transition, eye == Eye::Heart ? pink : amber,
         [eye, side](float u, float v) {
        const float oval = u * u + v * v;
        switch (eye) {
            case Eye::Heart: {
                const float y = -v;
                const float contour = u * u + y * y - 0.8F;
                return (std::abs(u) < 1.2F && std::abs(y) < 1.3F) &&
                    contour * contour * contour < u * u * y * y * y;
            }
            case Eye::Happy:
                return oval < 0.9F && v < -0.16F - 0.42F * (1.0F - u * u);
            case Eye::Sad: {
                const float slant = (v + side * u * 0.58F) * 1.5F;
                return u * u + slant * slant < 0.88F;
            }
            case Eye::Angry:
                return oval < 0.91F && v > 0.16F + side * u * 0.65F;
            case Eye::Surprised:
                return u * u * 1.5F + v * v * 0.65F < 1.0F;
            case Eye::Sleepy:
                return u * u + v * v * 12.0F < 1.0F;
            case Eye::Open:
            case Eye::Blink:
                return u * u * u * u + v * v * v * v < 0.88F;
        }
        return false;
    });
}

}  // namespace

template <typename Shape>
float FaceRenderer::Transition<Shape>::advance(Shape target, std::uint32_t elapsed_ms) {
    float remaining = static_cast<float>(elapsed_ms);
    if (visible != target) {
        constexpr float closing_ms = 90.0F;
        const float time_to_close = openness * closing_ms;
        if (remaining < time_to_close) {
            openness -= remaining / closing_ms;
            remaining = 0.0F;
        } else {
            remaining -= time_to_close;
            openness = 0.0F;
            visible = target;
        }
    }

    if (visible == target) {
        constexpr float opening_ms = 145.0F;
        openness = std::min(1.0F, openness + remaining / opening_ms);
    }
    return openness * openness * (3.0F - 2.0F * openness);
}

void FaceRenderer::render(const FacePose& pose, std::uint32_t time_ms, std::uint32_t* pixels) {
    if (!pixels) return;
    const auto elapsed = time_ms - last_frame_ms_;
    last_frame_ms_ = time_ms;
    const float left_scale = left_.advance(pose.left, elapsed);
    const float right_scale = right_.advance(pose.right, elapsed);
    const float mouth_scale = mouth_.advance(pose.mouth, elapsed);

    std::fill(pixels, pixels + width * height, background);
    draw_eye(pixels, left_.visible, 106, -1.0F, time_ms, left_scale);
    draw_eye(pixels, right_.visible, 214, 1.0F, time_ms, right_scale);
    if (mouth_.visible == Mouth::Hidden) return;

    const float laugh = std::sin(2 * pi * (time_ms % 420) / 420.0F);
    const float mouth_height = mouth_.visible == Mouth::Laugh ? 18.0F + 2.5F * laugh : 18.0F;
    draw(pixels, 160, 155, 32.0F, mouth_height * mouth_scale,
         amber, [mouth = mouth_.visible](float x, float y) {
        const float curve = 0.52F * (1.0F - x * x);
        switch (mouth) {
            case Mouth::Smile: return std::abs(x) < 0.88F && std::abs(y - curve) < 0.13F;
            case Mouth::Laugh: return x * x + y * y < 0.92F && y > -0.20F;
            case Mouth::Round: return x * x * 7.0F + y * y < 0.64F;
            case Mouth::Sad: return std::abs(x) < 0.62F && std::abs(y + curve) < 0.12F;
            case Mouth::Flat: return x * x * 1.8F + y * y * 34.0F < 1.0F;
            case Mouth::Hidden: return false;
        }
        return false;
    });
}

}  // namespace fido
