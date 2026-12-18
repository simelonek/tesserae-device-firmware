#pragma once

#include <stdbool.h>
#include <stdint.h>

/* Ignore contact bounce on both edges. Each arrow has its own clock so a
 * quick change of direction still counts. */
static inline bool sticky_arrow_press(int64_t *last_edge, int64_t now, bool pressed)
{
    int64_t idle = now - *last_edge;
    *last_edge = now;
    return pressed && idle >= 25000;
}
