#pragma once
#include "core/GL.h"

namespace zone1 {

enum class Pattern { Rock, Wood, Stone, Pineapple };
GLuint makeTexture(Pattern pattern);
}
