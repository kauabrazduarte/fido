#pragma once

#include <cstdint>

namespace fido {

class FaceRenderer {
public:
    static constexpr int width = 320;
    static constexpr int height = 240;

    // Renders one idle frame into an ARGB8888 framebuffer.
    void render(std::uint32_t elapsed_ms, std::uint32_t* pixels) const;
};

}  // namespace fido
