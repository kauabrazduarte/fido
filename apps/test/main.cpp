#include "fido/face_renderer.hpp"

#include <SDL.h>

#include <array>
#include <cstdint>
#include <iostream>

int main() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL could not start: " << SDL_GetError() << '\n';
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "FIDO — face preview",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        fido::FaceRenderer::width * 3,
        fido::FaceRenderer::height * 3,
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
    const std::uint32_t start = SDL_GetTicks();
    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT ||
                (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)) {
                running = false;
            }
        }

        face.render(SDL_GetTicks() - start, pixels.data());
        SDL_UpdateTexture(texture, nullptr, pixels.data(), fido::FaceRenderer::width * sizeof(std::uint32_t));
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
