#ifndef _VARINFO_H_
#define _VARINFO_H_

#include <stdio.h>

struct VarInfo {
    int line_index = 0;

    const char* stack_name = "";
    const char* func_name  = "";
    const char* file_name  = "";
};

VarInfo VarInfoConstructor ( int line_index, const char* stack_name, const char* func_name, const char* file_name);
void    PrintVarInfo       ( const VarInfo varinfo ); 

#endif