#ifndef MAIN_H
#define MAIN_H
#define DELIMS " \t\r\n"


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define Y "\033[1;33m" //yellow
#define G "\033[1;32m" //green
#define C "\033[1;36m" //cyan
#define RED "\033[1;31m" //RED
#define RST "\033[0m" //reset to default



char *mybash_read_line(void);

// Builtins
int mybash_echo(char **args);
int mybash_env(char **args);
int mybash_exit(char **args);
int mybash_cd(char **args);
int mybash_builtins(char **args);


void Getcwd(char *Dir, size_t Dirsize);
void printbanner(void);

#endif