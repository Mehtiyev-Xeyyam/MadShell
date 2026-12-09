#include "main.h"
#include "exec.h"
#include "parser.h"

char *mybash_read_line(void)
{
    char *buf;
    size_t bufsize = 0;
    char cwd[BUFSIZ];

    buf = NULL;

    if (isatty(STDIN_FILENO)) {
        Getcwd(cwd, sizeof(cwd));
        printf(C"💀%s💀 $> "RST,cwd);
        fflush(stdout);
    }

    if (getline(&buf, &bufsize,stdin) == -1) 
    {
        free(buf);
        buf = NULL; 
        if (feof(stdin) && isatty(STDIN_FILENO)) 
        {
            printf(RED"[EOF]"RST);
        }
        else 
        {
            printf(RED"Getline failed"RST);
        }
    }
    return buf;
}

int main(void)
{
    char *line;
    int   last_status = 0;

    // Get the line
    while ((line = mybash_read_line()))
    {
        // 1) lex 
        t_Token *tokens = tokenize(line);

        if (tokens != NULL && tokens[0].type != TOKEN_EOF)
        {
            /* 2) parse */
            t_cmd *cmd = parse(tokens);

            free_tokens(tokens);      //cmd owns its own copies 
            tokens = NULL;

            /* 3) execute */
            if (cmd != NULL)
            {
                last_status = mybash_exec(cmd);
                free_cmd(cmd);
            }
        }
        free_tokens(tokens);          // no-op if NULL or already freed
        free(line);
    }
    return last_status;
}