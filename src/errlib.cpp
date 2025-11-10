#include "../inc/errlib.h"

void log_error ( error_code error ) 
{
    switch (error)
    {
    case NO_ERROR:
        eprintf(GREEN "No error occured\n" RESET);
        break;
    
    case MEMORY_ALLOCATION_ERROR:
        eprintf(RED "Couldn't allocate memory\n" RESET);
        break;
    
    case EMPTY_STACK_POP_ERROR:
        eprintf(RED "Trying to pop from empty stack\n" RESET);
        break;
    
    case UNAVAILABLE_CAPACITY_ERROR:
        eprintf(RED "Stack has unavailable capacity\n" RESET);
        break;
    
    case NEGATIVE_SIZE_ERROR:
        eprintf(RED "Stack has negative size\n" RESET);
        break;
    
    case UNINITIALIZED_STACK_ERROR:
        eprintf(RED "Trying to work with uninitialized stack\n" RESET);
        break;
    
    case SIZE_GREATER_THAN_CAPACITY_ERROR:
        eprintf(RED "Stack actual size is greater than its capacity\n" RESET);
        break;
    
    default:
        eprintf(YELLOW "Couldn't identify error\n" RESET);    
    }

    return;
}