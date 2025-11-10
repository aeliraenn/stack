#ifndef _STACK_H_
#define _STACK_H_

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "errlib.h"
#include "colors.h"
#include "verify.h"



const ssize_t MAX_CAPACITY = 1000000;
const int INITIAL_CAPACITY = 100;

  

void           fill_poizon      ( stack_t* stack, int left, int right );
stack_t*       StackConstructor ( ssize_t initial_capacity DEBUG_MODE(, VarInfo varinfo) ); 
error_code     realloc_stack    ( stack_t* stack, ssize_t new_capacity );
error_code     destroy          ( stack_t* stack );
error_code     size             ( stack_t* stack, ssize_t* destination );
error_code     is_empty         ( stack_t* stack, int* destination );
error_code     top              ( stack_t* stack, stack_elem_t* destination );
error_code     push             ( stack_t* stack, stack_elem_t n );
error_code     pop              ( stack_t* stack, stack_elem_t* destination = NULL ); 

#endif