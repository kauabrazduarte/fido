#include "fido/face_renderer.hpp"

#include <algorithm>
#include <cmath>
#include <iterator>

namespace fido {
namespace {

constexpr std::uint32_t background = 0xFF080D16;
std::uint32_t color(float red, float green, float blue) {
    const auto channel = [](float value) {
        return static_cast<std::uint32_t>(std::clamp(value, 0.0F, 255.0F));
    };
    return 0xFF000000U | (channel(red) << 16U) | (channel(green) << 8U) | channel(blue);
}

struct Point {
    float x;
    float y;
};

// A softly tapered, smiling closed-eye shape in normalized coordinates.
constexpr Point outline[] = {
    {-1.00F, 0.22F}, {-0.95F, -0.18F}, {-0.78F, -0.50F}, {-0.50F, -0.73F}, {0.00F, -0.86F},
    {0.50F, -0.73F}, {0.78F, -0.50F}, {0.95F, -0.18F}, {1.00F, 0.22F},
    {0.99F, 0.55F}, {0.80F, 0.70F}, {0.55F, 0.62F}, {0.30F, 0.55F},
    {0.00F, 0.53F}, {-0.30F, 0.55F}, {-0.55F, 0.62F}, {-0.80F, 0.70F},
    {-0.99F, 0.55F}
};

bool inside_eye(float x, float y) {
    bool inside = false;
    for (std::size_t i = 0, j = std::size(outline) - 1; i < std::size(outline); j = i++) {
        const Point a = outline[i];
        const Point b = outline[j];
        const bool crosses = ((a.y > y) != (b.y > y)) &&
            (x < (b.x - a.x) * (y - a.y) / (b.y - a.y) + a.x);
        if (crosses) inside = !inside;
    }
    return inside;
}

}  // namespace

void FaceRenderer::render(std::uint32_t elapsed_ms, std::uint32_t* pixels) const {
    if (pixels == nullptr) return;
    std::fill(pixels, pixels + width * height, background);

    const float time = static_cast<float>(elapsed_ms) / 1000.0F;
    const float sway_x = 2.2F * std::sin(time * 1.05F);
    const float sway_y = 1.5F * std::sin(time * 0.82F + 0.7F);
    const float bounce = 1.0F + 0.025F * std::sin(time * 1.7F);

    // A relaxed, occasional blink. The short closed phase keeps the eyes readable.
    const float blink_phase = std::fmod(time + 0.35F, 4.6F);
    const float blink_distance = std::min(blink_phase, 4.6F - blink_phase);
    const float blink = blink_distance < 0.14F
        ? std::max(0.16F, blink_distance / 0.14F)
        : 1.0F;

    for (int eye = 0; eye < 2; ++eye) {
        const float center_x = (eye == 0 ? 91.0F : 229.0F) + sway_x;
        const float center_y = 119.0F + sway_y + (eye == 0 ? 0.0F : 0.5F);
        const float half_width = 48.0F * bounce;
        const float half_height = 34.0F * blink * bounce;
        const int left = std::max(0, static_cast<int>(center_x - half_width - 8.0F));
        const int right = std::min(width - 1, static_cast<int>(center_x + half_width + 8.0F));
        const int top = std::max(0, static_cast<int>(center_y - half_height - 8.0F));
        const int bottom = std::min(height - 1, static_cast<int>(center_y + half_height + 8.0F));

        for (int y = top; y <= bottom; ++y) {
            for (int x = left; x <= right; ++x) {
                const float nx = (static_cast<float>(x) - center_x) / half_width;
                const float ny = (static_cast<float>(y) - center_y) / half_height;
                if (inside_eye(nx, ny)) {
                    // A warm, almost peach highlight keeps the expression bright.
                    const float light = std::clamp(1.0F - 0.10F * ny, 0.88F, 1.0F);
                    pixels[y * width + x] = color(255.0F * light, 164.0F * light, 82.0F * light);
                }
            }
        }
    }
}

}  // namespace fido
