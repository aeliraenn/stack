#include "../inc/stack.h"

error_code size ( stack_t* stack, ssize_t* destination )
{
    assert(stack);
    assert(destination);

    *destination = stack->size;
    
    return NO_ERROR;
}

error_code destroy ( stack_t* stack )
{
    if (stack == NULL) {
        return UNINITIALIZED_STACK_ERROR;
    }

    if (stack->data == NULL) {
        return UNINITIALIZED_STACK_ERROR;
    }
    
    --stack->data; //stack->data was previously incremented
    free(stack->data);
    stack->data = NULL;

    free(stack);
    stack = NULL;

    return NO_ERROR;
}

error_code is_empty ( stack_t* stack, int* destination )
{
    if (stack == NULL) {
        return UNINITIALIZED_STACK_ERROR;
    }

    assert(destination);

    *destination = stack->size < 1;

    return NO_ERROR;
}

error_code top ( stack_t* stack, stack_elem_t* destination ) 
{
    assert(stack);
    assert(stack->data);
    assert(destination);

    assert(stack->size >= 1);

    *destination = stack->data[stack->size - 1]; 
    
    return NO_ERROR;
} 

void fill_poizon ( stack_t* stack, int left, int right )
{
    for(int i = left; i < right; i++) {
        stack->data[i] = POIZON_VALUE;
    }

    return;
}

stack_t* StackConstructor ( ssize_t initial_capacity DEBUG_MODE(, VarInfo varinfo) ) 
{
    DEBUG_MODE(PrintVarInfo(varinfo));

    stack_t* stack = (stack_t*)calloc(1, sizeof(stack_t));
    if (stack == NULL) {
        eprintf(RED "Calloc error when creating struct in init_stack\n" RESET);
        return NULL;
    }
    
    if (initial_capacity == -1) {
        initial_capacity = (ssize_t)INITIAL_CAPACITY;
    } 

    if (initial_capacity < 0 || initial_capacity > MAX_CAPACITY) {
        eprintf(RED "Trying to initialize stack with unavailable capacity value\n" RESET);
    }    
    
    stack->capacity = initial_capacity;
    stack->size = 0;
    
    stack->data = (stack_elem_t*)calloc(initial_capacity + 2, sizeof(stack_elem_t));
    if (stack == NULL) {
        eprintf(RED "Calloc error when creating data buffer in init_stack\n" RESET);
        return NULL;
    }
    
    stack->data[0] = CANARY_LEFT;
    ++stack->data;  //stack->data now points to usable data
    stack->data[stack->capacity] = CANARY_RIGHT;

    fill_poizon(stack, 0, stack->capacity);

    return stack;
}

error_code realloc_stack ( stack_t *stack, ssize_t new_capacity )
{
    if ( stack == NULL ) {
        return UNINITIALIZED_STACK_ERROR;
    }

    if (new_capacity < 0 || new_capacity > MAX_CAPACITY) {
        eprintf(RED "Error trying to realloc with unavailable capacity\n" RESET);
        return UNAVAILABLE_CAPACITY_ERROR;
    }

    if (new_capacity < stack->size) {
        stack->size = new_capacity;
    } 

    --stack->data; //since we incremented stack->data when we added left canary 
    stack->data = (stack_elem_t*)realloc(stack->data, (2 + new_capacity) * sizeof(stack_elem_t));
    
    if (stack->data == NULL) {
        eprintf(RED "Realloc error in realloc_stack\n" RESET);
        return MEMORY_ALLOCATION_ERROR;
    }

    stack->capacity = new_capacity;

    stack->data[0] = CANARY_LEFT;
    ++stack->data;
    stack->data[stack->capacity] = CANARY_RIGHT;

    if (new_capacity > stack->size) {
        fill_poizon(stack, stack->size, new_capacity);
    }

    return NO_ERROR;
}

error_code pop ( stack_t* stack, stack_elem_t* destination ) 
{
    stack_verify(stack);
    
    if (stack->size == 0) {
        DEBUG_MODE(stack_dump(stack));
        *destination = POIZON_VALUE;
        return EMPTY_STACK_POP_ERROR;
    }

    if (destination != NULL) {
        *destination = stack->data[stack->size - 1];
    }

    stack->data[stack->size - 1] = POIZON_VALUE;
    stack->size--;

    if (stack->size * 3 == stack->capacity) {
        realloc_stack(stack, stack->capacity / 3);
    }

    return NO_ERROR;
}

error_code push ( stack_t* stack, stack_elem_t n )
{
    stack_verify(stack);
    
    if (stack->size == stack->capacity) {
        // stack->capacity *= 2;
        // stack->data = (stack_elem_t*)realloc(stack->data, stack->capacity);
        // assert(stack->data);
        realloc_stack(stack, stack->capacity * 2);
    }

    stack->data[stack->size++] = n;
    
    return NO_ERROR;
}