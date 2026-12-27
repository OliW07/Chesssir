#pragma once

#include <Types.h>
#include <precompute.h>

constexpr Square mirrorSquare(int square) {
    return square ^ 56;
}
