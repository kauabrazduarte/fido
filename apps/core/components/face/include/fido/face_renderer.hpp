#pragma once

#include <cstdint>

namespace fido {

enum class Eye { Open, Happy, Heart, Blink, Sad, Angry, Surprised, Sleepy };
enum class Mouth { Hidden, Smile, Laugh, Round, Sad, Flat };

struct FacePose {
    Eye left = Eye::Open;
    Eye right = Eye::Open;
    Mouth mouth = Mouth::Hidden;
};

class FaceRenderer {
public:
    static constexpr int width = 320;
    static constexpr int height = 240;
    void render(const FacePose& pose, std::uint32_t time_ms, std::uint32_t* pixels);

private:
    template <typename Shape>
    struct Transition {
        Shape visible;
        float openness = 1.0F;

        float advance(Shape target, std::uint32_t elapsed_ms);
    };

    Transition<Eye> left_{Eye::Open};
    Transition<Eye> right_{Eye::Open};
    Transition<Mouth> mouth_{Mouth::Hidden};
    std::uint32_t last_frame_ms_ = 0;
};

}  // namespace fido
