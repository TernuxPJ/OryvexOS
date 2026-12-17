// OryvexOS Unified Design Tokens & Motion Physics System
// Shared across all glass surfaces, Dock, Dynamic Notch, Control Center, Context Menus, OSD, Search, and Settings.
#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <d2d1.h>
#include <algorithm>
#include <cmath>

namespace oryvex {

namespace motion {

// Unified animation durations (seconds)
inline constexpr double DUR_MICRO   = 0.12;   // hover highlight, active press feedback
inline constexpr double DUR_EXIT    = 0.165;  // crisp accelerated exit (out)
inline constexpr double DUR_ENTER   = 0.215;  // snappy fluid enter (in)
inline constexpr double DUR_MORPH   = 0.28;   // panel / notch organic morphing

// Fast Newton-Raphson cubic-bezier solver for (x1, y1, x2, y2)
inline double cubicBezier(double t, double x1, double y1, double x2, double y2) {
    t = std::clamp(t, 0.0, 1.0);
    if (t <= 0.0) return 0.0;
    if (t >= 1.0) return 1.0;
    const double cx = 3.0 * x1;
    const double bx = 3.0 * (x2 - x1) - cx;
    const double ax = 1.0 - cx - bx;
    const double cy = 3.0 * y1;
    const double by = 3.0 * (y2 - y1) - cy;
    const double ay = 1.0 - cy - by;
    double u = t;
    for (int i = 0; i < 6; ++i) {
        const double x = ((ax * u + bx) * u + cx) * u - t;
        const double dx = (3.0 * ax * u + 2.0 * bx) * u + cx;
        if (std::fabs(x) < 1e-6) break;
        if (std::fabs(dx) < 1e-6) break;
        u = std::clamp(u - x / dx, 0.0, 1.0);
    }
    return ((ay * u + by) * u + cy) * u;
}

// Snappy Apple-grade Enter (in) curve: cubic-bezier(0.22, 1.0, 0.36, 1.0)
inline double easeOutIn(double t) {
    return cubicBezier(t, 0.22, 1.0, 0.36, 1.0);
}

// Crisp accelerated Exit (out) curve: cubic-bezier(0.4, 0.0, 1.0, 1.0)
inline double easeInOutExit(double t) {
    return cubicBezier(t, 0.40, 0.0, 1.0, 1.0);
}

// Smooth symmetric S-curve for morphs & crossfades
inline double easeInOutSmooth(double t) {
    return cubicBezier(t, 0.45, 0.0, 0.55, 1.0);
}

// Normalized analytical spring curve: guaranteed f(0) == 0.0 and f(1) == 1.0 (zero end-snap)
inline double springNormalized(double t, double zeta = 0.72, double omega = 13.5) {
    t = std::clamp(t, 0.0, 1.0);
    if (t <= 0.0) return 0.0;
    if (t >= 1.0) return 1.0;
    auto raw = [&](double u) {
        if (zeta < 0.999) {
            const double wd = omega * std::sqrt(1.0 - zeta * zeta);
            return 1.0 - std::exp(-zeta * omega * u) * (std::cos(wd * u) + (zeta * omega / wd) * std::sin(wd * u));
        }
        return 1.0 - std::exp(-omega * u) * (1.0 + omega * u);
    };
    const double endVal = raw(1.0);
    return (endVal > 1e-6) ? (raw(t) / endVal) : t;
}

// Frame-rate-independent exponential smoothing (identical feel at 60Hz, 120Hz, 165Hz, 240Hz)
inline float expSmooth(float current, float target, float speed, double dt) {
    const double clampedDt = std::clamp(dt, 0.0, 0.05);
    const float alpha = 1.0f - std::exp(-speed * (float)clampedDt);
    const float next = current + (target - current) * alpha;
    return (std::fabs(target - next) < 1e-4f) ? target : next;
}

// Interruptible mid-flight 1D spring integrator (semi-implicit Euler with sub-stepping for stability)
struct Spring1D {
    double value     = 0.0;
    double target    = 0.0;
    double velocity  = 0.0;
    double stiffness = 360.0;
    double damping   = 0.82;   // damping ratio (0.7-0.88 snappy organic, >=1.0 critically damped)

    void snap(double v) { value = target = v; velocity = 0.0; }

    bool step(double dt, double epsPos = 0.0008, double epsVel = 0.005) {
        dt = std::clamp(dt, 0.0, 0.05);
        if (dt <= 0.0) return std::fabs(target - value) > epsPos || std::fabs(velocity) > epsVel;
        const int steps = (dt > 0.008) ? 2 : 1;
        const double h = dt / steps;
        const double c = 2.0 * damping * std::sqrt(stiffness);
        for (int i = 0; i < steps; ++i) {
            const double acc = stiffness * (target - value) - c * velocity;
            velocity += acc * h;
            value    += velocity * h;
        }
        if (std::fabs(target - value) <= epsPos && std::fabs(velocity) <= epsVel) {
            value = target;
            velocity = 0.0;
            return false;
        }
        return true;
    }
};

}  // namespace motion

namespace tokens {

// Glass surface veil calibrated for Dark (obsidian-slate) and Light (frosted alabaster) modes
inline D2D1_COLOR_F glassVeil(bool dark, float strength = 1.0f) {
    if (dark) return D2D1::ColorF(0.055f, 0.072f, 0.105f, 0.54f * strength);   // #0E121B deep obsidian-slate
    return D2D1::ColorF(0.972f, 0.980f, 0.992f, 0.68f * strength);           // #F8FAFD frosted alabaster
}

// Subtle 1px outer glass rim border
inline D2D1_COLOR_F glassBorder(bool dark, float alpha = 1.0f) {
    if (dark) return D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.14f * alpha);
    return D2D1::ColorF(0.06f, 0.09f, 0.16f, 0.10f * alpha);
}

// Luminous top-edge specular inner highlight simulating overhead light refraction
inline D2D1_COLOR_F glassTopSpecular(bool dark, float alpha = 1.0f) {
    if (dark) return D2D1::ColorF(0.75f, 0.90f, 1.0f, 0.22f * alpha);
    return D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.85f * alpha);
}

// OryvexOS brand accent (cyan-to-sky luminous accent in dark mode, crisp azure in light mode)
inline D2D1_COLOR_F accent(bool dark, float alpha = 1.0f) {
    if (dark) return D2D1::ColorF(0.22f, 0.74f, 0.97f, alpha);   // #38BDF8 sky-cyan
    return D2D1::ColorF(0.01f, 0.52f, 0.78f, alpha);             // #0284C7 deep azure
}

// Secondary indigo highlight for gradient pairs
inline D2D1_COLOR_F accentSecondary(bool dark, float alpha = 1.0f) {
    if (dark) return D2D1::ColorF(0.51f, 0.55f, 0.97f, alpha);   // #818CF8 indigo
    return D2D1::ColorF(0.31f, 0.27f, 0.90f, alpha);             // #4F46E5 indigo
}

// Primary high-contrast ink (WCAG AA+ over glass)
inline D2D1_COLOR_F inkPrimary(bool dark, float alpha = 1.0f) {
    if (dark) return D2D1::ColorF(0.96f, 0.97f, 0.99f, 0.95f * alpha);
    return D2D1::ColorF(0.06f, 0.09f, 0.15f, 0.92f * alpha);
}

// Secondary muted ink
inline D2D1_COLOR_F inkSecondary(bool dark, float alpha = 1.0f) {
    if (dark) return D2D1::ColorF(0.78f, 0.83f, 0.90f, 0.72f * alpha);
    return D2D1::ColorF(0.20f, 0.25f, 0.33f, 0.72f * alpha);
}

// Micro-interaction hover & active press surface fills
inline D2D1_COLOR_F hoverFill(bool dark, float alpha = 1.0f) {
    if (dark) return D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.085f * alpha);
    return D2D1::ColorF(0.06f, 0.09f, 0.16f, 0.055f * alpha);
}

inline D2D1_COLOR_F pressFill(bool dark, float alpha = 1.0f) {
    if (dark) return D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.145f * alpha);
    return D2D1::ColorF(0.06f, 0.09f, 0.16f, 0.105f * alpha);
}

// Concentric inner corner radius helper (outerRadius - padding, floored at 4px)
inline float innerRadius(float outerRadius, float padding) {
    return std::max(4.0f, outerRadius - padding);
}

}  // namespace tokens

}  // namespace oryvex
