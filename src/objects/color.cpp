#include <cmath>

#include <objects/interval.hpp>
#include <objects/color.hpp>
#include <objects/vec3.hpp>

// color utility function definitions
double linear_to_gamma(double linear) {
  if(linear > 0) {
    return std::sqrt(linear);
  }
  return 0;
}

color get_color_byte(color c) {
    // Gamma correction with gamma=2.0
    c = color(std::sqrt(c.x()), std::sqrt(c.y()), std::sqrt(c.z()));

    // Clamp to [0, 1]
    auto clamp = [](double x) {
        if (x < 0) return 0.0;
        if (x > 1) return 1.0;
        return x;
        };

    int ir = static_cast<int>(256 * clamp(c.x()));
    int ig = static_cast<int>(256 * clamp(c.y()));
    int ib = static_cast<int>(256 * clamp(c.z()));

    return color(ir, ig, ib);
}