#include <glitchbong/animation/Animation.hpp>
#include <glitchbong/physics/Collision.hpp>
#include <glitchbong/render/Camera2D.hpp>

#include <array>
#include <iostream>

namespace {

int failures = 0;

void expect(const bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAILED: " << message << '\n';
        ++failures;
    }
}

} // namespace

int main() {
    constexpr gb::Rect origin{{0.0F, 0.0F}, {10.0F, 10.0F}};
    constexpr gb::Rect overlapping{{5.0F, 5.0F}, {10.0F, 10.0F}};
    constexpr gb::Rect touching{{10.0F, 0.0F}, {10.0F, 10.0F}};
    constexpr gb::Rect separated{{20.0F, 20.0F}, {5.0F, 5.0F}};

    expect(gb::collision::overlaps(origin, overlapping), "overlapping rectangles collide");
    expect(!gb::collision::overlaps(origin, touching), "touching edges are not penetration");
    expect(!gb::collision::overlaps(origin, separated), "separated rectangles do not collide");

    gb::Rect moving{{0.0F, 0.0F}, {10.0F, 10.0F}};
    constexpr gb::Rect wall{{15.0F, 0.0F}, {10.0F, 10.0F}};
    constexpr std::array walls{wall};
    gb::collision::moveAndSlide(moving, {8.0F, 0.0F}, walls);
    expect(moving.position.x == 5.0F, "horizontal collision stops at the wall");

    gb::Animator animator;
    animator.play(gb::AnimationClip{{
        {{{0.0F, 0.0F}, {16.0F, 16.0F}}, 0.1F},
        {{{16.0F, 0.0F}, {16.0F, 16.0F}}, 0.1F},
    }});
    animator.update(0.11F);
    expect(animator.frameIndex() == 1, "animation advances after a frame duration");
    animator.update(0.1F);
    expect(animator.frameIndex() == 0, "looping animation returns to its first frame");

    gb::Camera2D camera;
    camera.setPosition({100.0F, 50.0F});
    camera.setZoom(2.0F);
    const gb::Vec2 screen = camera.worldToScreen(gb::Vec2{120.0F, 60.0F});
    expect(screen.x == 40.0F && screen.y == 20.0F,
           "camera translates and scales world coordinates");

    expect(origin.contains({5.0F, 5.0F}), "rectangle contains an interior point");
    expect(!origin.contains({11.0F, 5.0F}), "rectangle rejects an exterior point");

    if (failures == 0) {
        std::cout << "All collision tests passed.\n";
    }
    return failures == 0 ? 0 : 1;
}
