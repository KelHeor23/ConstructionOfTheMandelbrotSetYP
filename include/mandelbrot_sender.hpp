#pragma once

#include "mandelbrot_fractal_utils.hpp"
#include "types_sfml.hpp"

#include <stdexec/execution.hpp>

constexpr size_t displayFreq = 10;

using namespace std::chrono_literals;
namespace ex = stdexec;

namespace mandelbrot {

static auto MakeComputeSender(RenderSettings settings, ViewPort viewport, bool need_rerender) {
    static AvrTimeCounter time_counter;
    return ex::then([settings, viewport, need_rerender](FrameBuffer *fb) {
        if (need_rerender)
            return fb;
        
        time_counter.Start();

        const std::uint32_t width = fb->width;
        const std::uint32_t height = fb->height;

        for (std::uint32_t y = 0; y < height; ++y) {
            for (std::uint32_t x = 0; x < width; ++x) {
                const auto c = Pixel2DToComplex(x, y, viewport, width, height);
                const auto iterations = CalculateIterationsForPoint(c, settings.max_iterations, settings.escape_radius);
                const auto color = IterationsToColor(iterations, settings.max_iterations);

                const size_t idx = ((y * width) + x) * 4;
                fb->rgba[idx + 0] = color.r;
                fb->rgba[idx + 1] = color.g;
                fb->rgba[idx + 2] = color.b;
                fb->rgba[idx + 3] = 255;
            }
        }

        time_counter.End();
        if (time_counter.Count() % displayFreq == 0) {
            std::println("\nAverage compute time: {} ms over {} frames", time_counter.GetAvr(),
                time_counter.Count());
        }
        return fb;
    });
}

}  // namespace mandelbrot
