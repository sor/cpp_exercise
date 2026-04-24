#ifndef TYPES_H
#define TYPES_H

#include <cstdint>
#include <vector>
#include <string>

#define MAX_ENTITIES  512
#define FIXED_SCALE   1000
#define WORLD_WIDTH   60000
#define WORLD_HEIGHT  60000

typedef unsigned short  u16;
typedef unsigned int    u32;
typedef unsigned long   u64;
typedef short           s16;
typedef int             s32;

typedef std::vector<std::vector<float>> GridFloat;
typedef std::vector<std::vector<int>>   GridInt;

#endif // TYPES_H
