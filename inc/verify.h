#ifndef _VERIFY_H_
#define _VERIFY_H_

#define DEBUG

#include "errlib.h"
#include "varinfo.h"

#ifdef DEBUG
#define init_stack(name, initial_capacity) \
        stack_t * name = StackConstructor(initial_capacity, VarInfoConstructor(__LINE__, #name, __func__, __FILE__))
#define DEBUG_MODE(...) __VA_ARGS__
#else 
#define init_stack(name, initial_capacity) \
        stack_t * name = StackConstructor(initial_capacity)
#define DEBUG_MODE(...)
#endif

#define POIZON_VALUE  0xDEADBEEF
#define CANARY_LEFT   0xD0A00000
#define CANARY_RIGHT  0x58B35940 

typedef int stack_elem_t;

const int MaxElementsPrinted = 20;

typedef struct {
    ssize_t  capacity = 0;
    ssize_t  size = 0;
    
    stack_elem_t* data = NULL;
} stack_t;  

#define stack_verify(stack) do {                                     \
                                error_code _error = verify(stack);   \
                                if (_error != NO_ERROR) {            \
                                    DEBUG_MODE(stack_dump(stack));   \
                                    log_error(_error);               \
                                }                                    \
                            } while(0)                               

#define stack_dump(stack) dump(stack, VarInfoConstructor(__LINE__, #stack, __func__, __FILE__))

error_code  verify  ( stack_t* stack );
void        dump    ( stack_t* stack, VarInfo varinfo );

#endif