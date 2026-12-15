#include "fido/face_renderer.hpp"

#include <SDL.h>

#include <array>
#include <cstdint>
#include <iostream>
#include <string_view>

namespace {

constexpr int width = 960;
constexpr int face_height = 576;
constexpr int row_height = 45;
constexpr int button_width = 96;
constexpr int button_start = 162;
constexpr std::array<std::string_view, 3> rows{"OLHO ESQ", "OLHO DIR", "BOCA"};
constexpr std::array<std::string_view, 8> eyes{
    "ABERTO", "FELIZ", "CORACAO", "PISCA", "TRISTE", "BRAVO", "SURPRESO", "SONO"
};
constexpr std::array<std::string_view, 6> mouths{
    "OCULTA", "SORRISO", "RISADA", "REDONDA", "TRISTE", "RETA"
};

// Five by seven glyphs for the preview controls.
constexpr std::array<std::array<unsigned, 7>, 26> font{{
    {14,17,17,31,17,17,17}, {30,17,17,30,17,17,30}, {14,17,16,16,16,17,14},
    {30,17,17,17,17,17,30}, {31,16,16,30,16,16,31}, {31,16,16,30,16,16,16},
    {14,17,16,23,17,17,15}, {17,17,17,31,17,17,17}, {14,4,4,4,4,4,14},
    {7,2,2,2,18,18,12}, {17,18,20,24,20,18,17}, {16,16,16,16,16,16,31},
    {17,27,21,21,17,17,17}, {17,25,21,19,17,17,17}, {14,17,17,17,17,17,14},
    {30,17,17,30,16,16,16}, {14,17,17,17,21,18,13}, {30,17,17,30,20,18,17},
    {15,16,16,14,1,1,30}, {31,4,4,4,4,4,4}, {17,17,17,17,17,17,14},
    {17,17,17,17,17,10,4}, {17,17,17,21,21,27,17}, {17,17,10,4,10,17,17},
    {17,17,10,4,4,4,4}, {31,1,2,4,8,16,31}
}};

void label(SDL_Renderer* renderer, std::string_view text, const SDL_Rect& area) {
    const int start_x = area.x + (area.w - static_cast<int>(text.size()) * 10) / 2;
    const int start_y = area.y + (area.h - 14) / 2;
    SDL_SetRenderDrawColor(renderer, 255, 226, 215, 255);
    for (int i = 0; i < static_cast<int>(text.size()); ++i) {
        if (text[i] == ' ') continue;
        const auto& glyph = font[text[i] - 'A'];
        for (int y = 0; y < 7; ++y) {
            for (int x = 0; x < 5; ++x) {
                if (glyph[y] & (16U >> x)) {
                    const SDL_Rect pixel{start_x + i * 10 + x * 2, start_y + y * 2, 2, 2};
                    SDL_RenderFillRect(renderer, &pixel);
                }
            }
        }
    }
}

SDL_Rect button(int row, int column) {
    return {button_start + column * button_width, face_height + 6 + row * row_height,
            button_width - 5, row_height - 8};
}

int choices(int row) {
    return row == 2 ? mouths.size() : eyes.size();
}

}  // namespace

int main() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL could not start: " << SDL_GetError() << '\n';
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "FIDO — face preview",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width,
        face_height + row_height * 3 + 10,
        SDL_WINDOW_SHOWN
    );
    SDL_Renderer* renderer = window ? SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    ) : nullptr;
    if (!renderer && window) renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    SDL_Texture* texture = renderer ? SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        fido::FaceRenderer::width,
        fido::FaceRenderer::height
    ) : nullptr;

    if (!window || !renderer || !texture) {
        std::cerr << "Could not create preview window: " << SDL_GetError() << '\n';
        if (texture) SDL_DestroyTexture(texture);
        if (renderer) SDL_DestroyRenderer(renderer);
        if (window) SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    fido::FaceRenderer face;
    std::array<std::uint32_t, fido::FaceRenderer::width * fido::FaceRenderer::height> pixels{};
    std::array<int, 3> selected{};
    std::uint32_t started = SDL_GetTicks();
    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT ||
                (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)) {
                running = false;
            }
            if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                const SDL_Point point{event.button.x, event.button.y};
                for (int row = 0; row < 3; ++row) {
                    for (int col = 0; col < choices(row); ++col) {
                        const auto rect = button(row, col);
                        if (SDL_PointInRect(&point, &rect)) {
                            selected[row] = col;
                        }
                    }
                }
            }
        }

        const fido::FacePose pose{static_cast<fido::Eye>(selected[0]), static_cast<fido::Eye>(selected[1]),
                                  static_cast<fido::Mouth>(selected[2])};
        face.render(pose, SDL_GetTicks() - started, pixels.data());
        SDL_UpdateTexture(texture, nullptr, pixels.data(), fido::FaceRenderer::width * sizeof(std::uint32_t));
        SDL_SetRenderDrawColor(renderer, 26, 20, 34, 255);
        SDL_RenderClear(renderer);
        constexpr SDL_Rect face_area{96, 0, 768, face_height};
        SDL_RenderCopy(renderer, texture, nullptr, &face_area);
        for (int row = 0; row < 3; ++row) {
            label(renderer, rows[row], {12, button(row, 0).y, 130, button(row, 0).h});
            for (int col = 0; col < choices(row); ++col) {
                const auto rect = button(row, col);
                if (selected[row] == col) SDL_SetRenderDrawColor(renderer, 112, 54, 62, 255);
                else SDL_SetRenderDrawColor(renderer, 51, 37, 57, 255);
                SDL_RenderFillRect(renderer, &rect);
                label(renderer, row == 2 ? mouths[col] : eyes[col], rect);
            }
        }
        SDL_RenderPresent(renderer);
        SDL_Delay(8);
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
