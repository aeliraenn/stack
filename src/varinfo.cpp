#include "../inc/varinfo.h"

VarInfo VarInfoConstructor ( int line_index, const char* stack_name, const char* func_name, const char* file_name)
{
    VarInfo varinfo = {
        varinfo.line_index = line_index,
        varinfo.stack_name = stack_name,
        varinfo.func_name  = func_name,
        varinfo.file_name  = file_name 
    };

    return varinfo;
}

void PrintVarInfo ( const VarInfo varinfo ) 
{
    printf("\"%s\" %s, %s: %d\n", varinfo.stack_name, varinfo.file_name, varinfo.func_name, varinfo.line_index);

    return;
}
