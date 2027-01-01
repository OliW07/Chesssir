#pragma once

#include <string_view>

#include "board/state.h"

void parseFenString(std::string_view fen, BoardState& state);
