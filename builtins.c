#include "main.h"
#include "builtins.h"

extern char **environ;

t_builtin g_builtin[] =
{
    {.builtin_name = "echo", .func  = mybash_echo},
    {.builtin_name = "env",  .func  = mybash_env},
    {.builtin_name = "exit", .func  = mybash_exit},
    {.builtin_name = "cd",   .func = mybash_cd},
    {.builtin_name = "builtins", .func = mybash_builtins},
    {.builtin_name = NULL,   .func  = NULL}
};



int mybash_builtins(char **args)
{
    (void)args;
    for (int i = 0; g_builtin[i].builtin_name ; i++) {
        printf("%s \n", g_builtin[i].builtin_name);
    }
    return 0;
}

int mybash_cd(char **args)
{
    char *path = args[1];
        if (args[1] && args[2])
    {
        fprintf(stderr, "cd: too many arguments\n");
        return 1;
    }
    
    if (path == NULL)
    {
        path = getenv("HOME");
        if (path == NULL)
        {
            fprintf(stderr, "cd: HOME not set\n");
            return 1;
        }
    }

    if (chdir(path) == -1) 
    {
        perror("cd");
        return 1;
    }
    return 0;
}

int mybash_exit(char **args)
{
    (void)args;
    exit(EXIT_SUCCESS);
}

int mybash_echo(char **args)
{
    for (int i = 1; args[i]; i++)
        printf(i == 1 ? "%s" : " %s", args[i]);
    printf("\n");
    return 0;
}

int mybash_env(char **args)
{
    (void)args;
    for (char **env = environ; *env; env++)
        printf("%s\n", *env);
    return 0;
}


