#include "main.h"

typedef struct s_builtin
{
    const char *builtin_name;
    int (*func)(char **);
} t_builtin;

extern t_builtin g_builtin[];


