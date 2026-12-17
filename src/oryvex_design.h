// OryvexOS Unified Prism Aurora Design Tokens & Kinetic Motion Physics Engine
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

// Unified next-gen kinetic animation durations (seconds) — snappier & more fluid than legacy OS curves
inline constexpr double DUR_MICRO   = 0.105;  // hover spotlight, active press feedback
inline constexpr double DUR_EXIT    = 0.140;  // crisp accelerated exit (out)
inline constexpr double DUR_ENTER   = 0.195;  // kinetic fluid bloom enter (in)
inline constexpr double DUR_MORPH   = 0.245;  // panel / notch organic liquid morphing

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

// OryvexOS Kinetic Enter curve: immediate velocity burst with silky magnetic settle
inline double easeOutIn(double t) {
    return cubicBezier(t, 0.16, 1.0, 0.30, 1.0);
}

// Crisp accelerated Exit (out) curve: zero-lag clean dismissal
inline double easeInOutExit(double t) {
    return cubicBezier(t, 0.45, 0.0, 1.0, 1.0);
}

// Smooth symmetric S-curve for liquid morphs & crossfades
inline double easeInOutSmooth(double t) {
    return cubicBezier(t, 0.42, 0.0, 0.58, 1.0);
}

// Normalized analytical spring curve: guaranteed f(0) == 0.0 and f(1) == 1.0 (zero end-snap)
inline double springNormalized(double t, double zeta = 0.66, double omega = 15.2) {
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

// High-energy kinetic spring for context menus, action islands, and interactive pills
inline double springKinetic(double t) {
    return springNormalized(t, 0.60, 16.5);
}

// Staggered item cascade progress helper (returns 0..1 eased progress for item `index`)
inline float staggerProgress(double elapsed, int index, double baseDelay = 0.038, double step = 0.011, double dur = 0.19) {
    const double ti = elapsed - baseDelay - std::min(index, 16) * step;
    if (ti <= 0.0) return 0.0f;
    return (float)easeOutIn(std::min(1.0, ti / dur));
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
    double stiffness = 440.0;
    double damping   = 0.78;   // lively kinetic spring with zero oscillation jitter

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

// OryvexOS Prism Aurora glass veil: deep obsidian-sapphire in Dark mode, crystalline pearl frost in Light mode
inline D2D1_COLOR_F glassVeil(bool dark, float strength = 1.0f) {
    if (dark) return D2D1::ColorF(0.038f, 0.056f, 0.098f, 0.56f * strength);   // #0A0E19 deep obsidian-sapphire
    return D2D1::ColorF(0.955f, 0.975f, 1.000f, 0.66f * strength);           // #F4F9FF crystalline pearl frost
}

// Crisp 1px luminous outer prism rim border
inline D2D1_COLOR_F glassBorder(bool dark, float alpha = 1.0f) {
    if (dark) return D2D1::ColorF(0.62f, 0.86f, 1.0f, 0.19f * alpha);
    return D2D1::ColorF(0.14f, 0.28f, 0.52f, 0.13f * alpha);
}

// Luminous top-edge specular inner highlight simulating curved optical crystal refraction
inline D2D1_COLOR_F glassTopSpecular(bool dark, float alpha = 1.0f) {
    if (dark) return D2D1::ColorF(0.45f, 0.85f, 1.0f, 0.34f * alpha);
    return D2D1::ColorF(1.0f, 1.0f, 1.0f, 0.92f * alpha);
}

// Subtle bottom counter-reflection rim for depth
inline D2D1_COLOR_F glassBottomRim(bool dark, float alpha = 1.0f) {
    if (dark) return D2D1::ColorF(0.58f, 0.52f, 1.0f, 0.16f * alpha);
    return D2D1::ColorF(0.35f, 0.55f, 0.92f, 0.14f * alpha);
}

// OryvexOS signature electric cyan-sky accent
inline D2D1_COLOR_F accent(bool dark, float alpha = 1.0f) {
    if (dark) return D2D1::ColorF(0.14f, 0.83f, 0.95f, alpha);   // #22D3EE electric cyan
    return D2D1::ColorF(0.01f, 0.52f, 0.82f, alpha);             // #0284D1 crystal azure
}

// Secondary aurora violet-indigo highlight for gradient pairs
inline D2D1_COLOR_F accentSecondary(bool dark, float alpha = 1.0f) {
    if (dark) return D2D1::ColorF(0.51f, 0.45f, 0.98f, alpha);   // #8173FA aurora violet
    return D2D1::ColorF(0.39f, 0.40f, 0.95f, alpha);             // #6366F1 vivid indigo
}

// Primary high-contrast ink (WCAG AA+ over glass)
inline D2D1_COLOR_F inkPrimary(bool dark, float alpha = 1.0f) {
    if (dark) return D2D1::ColorF(0.96f, 0.98f, 1.00f, 0.96f * alpha);
    return D2D1::ColorF(0.05f, 0.08f, 0.16f, 0.93f * alpha);
}

// Secondary muted ink
inline D2D1_COLOR_F inkSecondary(bool dark, float alpha = 1.0f) {
    if (dark) return D2D1::ColorF(0.76f, 0.83f, 0.93f, 0.74f * alpha);
    return D2D1::ColorF(0.18f, 0.24f, 0.36f, 0.74f * alpha);
}

// Micro-interaction hover & active press surface fills
inline D2D1_COLOR_F hoverFill(bool dark, float alpha = 1.0f) {
    if (dark) return D2D1::ColorF(0.45f, 0.82f, 1.0f, 0.11f * alpha);
    return D2D1::ColorF(0.06f, 0.22f, 0.48f, 0.065f * alpha);
}

inline D2D1_COLOR_F pressFill(bool dark, float alpha = 1.0f) {
    if (dark) return D2D1::ColorF(0.45f, 0.82f, 1.0f, 0.18f * alpha);
    return D2D1::ColorF(0.06f, 0.22f, 0.48f, 0.12f * alpha);
}

// Concentric inner corner radius helper (outerRadius - padding, floored at 4px)
inline float innerRadius(float outerRadius, float padding) {
    return std::max(4.0f, outerRadius - padding);
}

}  // namespace tokens

}  // namespace oryvex
