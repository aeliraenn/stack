#ifndef _ERRLIB_H_
#define _ERRLIB_H_

#include <stdio.h>

#include "colors.h"

#define eprintf(format, ...) fprintf(stderr, format, ##__VA_ARGS__)

enum error_code {
    NO_ERROR,

    MEMORY_ALLOCATION_ERROR,
    EMPTY_STACK_POP_ERROR,
    UNAVAILABLE_CAPACITY_ERROR,
    NEGATIVE_SIZE_ERROR,
    UNINITIALIZED_STACK_ERROR,
    SIZE_GREATER_THAN_CAPACITY_ERROR,

    LEFT_CANARY_ERROR,
    RIGHT_CANARY_ERROR,
    POIZON_ERROR
};

void log_error( error_code error );

#endif