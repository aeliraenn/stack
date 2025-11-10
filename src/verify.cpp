#include "../inc/verify.h"

error_code verify ( stack_t* stack ) 
{
    if (stack == NULL)                                    return UNINITIALIZED_STACK_ERROR;
    if (stack->data == NULL)                              return UNINITIALIZED_STACK_ERROR;
    if (stack->capacity < 0)                              return UNAVAILABLE_CAPACITY_ERROR;
    if (stack->size < 0)                                  return NEGATIVE_SIZE_ERROR;
    if (stack->size > stack->capacity)                    return SIZE_GREATER_THAN_CAPACITY_ERROR;
    if (*(stack->data - 1) != CANARY_LEFT)                return LEFT_CANARY_ERROR;
    if (*(stack->data + stack->capacity) != CANARY_RIGHT) return RIGHT_CANARY_ERROR;
    
    return NO_ERROR;
}

void dump ( stack_t* stack, VarInfo varinfo )
{
    eprintf("\nStackDump called from %s: in function %s, line %d\n", varinfo.file_name, varinfo.func_name, varinfo.line_index);
    
    eprintf("%s ", varinfo.stack_name);
    eprintf("[");
    if (stack == NULL) {
        eprintf(RED "NULL" RESET, "]");
        eprintf(RED "(!BAD!)\n" RESET);
    }
    else {
        eprintf(GREEN "%x" RESET, stack);
        eprintf("]\n");
    }

    eprintf("\t{\n");

    if (stack) {
        if (stack->size > stack->capacity || stack->size < 0) {
            eprintf(RED "\tsize = %ld (!BAD!)\n" RESET, stack->size);
        }
        else {
            eprintf(GREEN "\tsize = %ld\n" RESET, stack->size);
        }

        if (stack->size > stack->capacity || stack->capacity < 0) {
            eprintf(RED "\tcapacity = %ld (!BAD!)\n" RESET, stack->capacity);
        }
        else {
            eprintf(GREEN "\tcapacity = %ld\n" RESET, stack->capacity);
        }

        eprintf("\tdata [");
        if (stack->data == NULL) {
            eprintf(RED "NULL" RESET, "]");
            eprintf(RED "(!BAD!)\n" RESET);

            eprintf("\t\t{\n");
        }
        else {
            eprintf(GREEN "%x" RESET, stack->data);
            eprintf("]\n");

            eprintf("\t\t{\n");

            eprintf((*(stack->data -1) == CANARY_LEFT) ? GREEN : RED);
            eprintf("\t\t  [%2ld] = %x (CANARY) \n" RESET, -1, *(stack->data - 1));
            for (ssize_t i = 0; i < stack->capacity; i++) {
                if (i >= MaxElementsPrinted) {
                    eprintf("\t\t\t...\n\n");
                    break;
                }

                if (stack->data[i] == POIZON_VALUE) {
                    eprintf("\t\t  [%2ld] = %x (POIZON)\n", i, POIZON_VALUE);
                }
                else {
                    eprintf("\t\t  [%2ld] = %10d\n", i, stack->data[i]);
                    
                }
            }

            eprintf((*(stack->data + stack->capacity) == CANARY_RIGHT) ? GREEN : RED);
            eprintf("\t\t  [%2ld] = %x (CANARY) \n" RESET, stack->capacity, stack->data[stack->capacity]);
        }

        eprintf("\t\t}\n");
    }
    
    eprintf("\t}\n");

    return;
}
