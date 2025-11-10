#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../inc/stack.h"
#include "../inc/verify.h"
#include "../inc/errlib.h"

int main()
{
    srand(time(NULL));

    error_code error = NO_ERROR;
    stack_elem_t n = 0;
    init_stack(stack, 10);

    stack_verify(stack);
    stack_dump(stack);

    
    for (int i = 0; i < 500; i++) {
        if (i % 10 == 7) {
            error = pop(stack, &n);
            //printf("popped: %d\n", n);
            continue;
        }
        error = push(stack, i);
        //printf("pushed: %d\n", stack->data[stack->size - 1]);
    }
    
    stack_verify(stack);

    stack_dump(stack);

    destroy(stack);

    return 0;
}

