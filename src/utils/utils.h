#pragma once

#include <precompute.h>
#include <types.h>

constexpr Square mirrorSquare(int square) {
    return square ^ 56;
}
