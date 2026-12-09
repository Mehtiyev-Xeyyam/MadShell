#include "builtins.h"
#include "exec.h"
#include <fcntl.h>

static int apply_redirs(t_redir *r)
{
    for (; r != NULL; r = r->next)
    {
        int flags;
        int target_fd;

        if (r->type == TOKEN_REDIRIN)               /* <  */
        {
            flags     = O_RDONLY;
            target_fd = STDIN_FILENO;
        }
        else if (r->type == TOKEN_REDIR_APPEND)     /* >> */
        {
            flags     = O_WRONLY | O_CREAT | O_APPEND;
            target_fd = STDOUT_FILENO;
        }
        else                                        /* >  */
        {
            flags     = O_WRONLY | O_CREAT | O_TRUNC;
            target_fd = STDOUT_FILENO;
        }

        int fd = open(r->target, flags, 0644);
        if (fd == -1)
        {
            perror(r->target);
            return -1;
        }
        if (dup2(fd, target_fd) == -1)
        {
            perror("dup2");
            close(fd);
            return -1;
        }
        close(fd);
    }
    return 0;
}


static int decode_status(int status)
{
    if (WIFEXITED(status))
        return WEXITSTATUS(status);
    if (WIFSIGNALED(status))
        return 128 + WTERMSIG(status);
    return 1;
}


static int run_pipeline(t_cmd *cmd)
{
    int   prev_read = -1;      /* read end of the previous pipe, or -1 */
    pid_t last_pid  = -1;
    int   started   = 0;

    for (t_cmd *c = cmd; c != NULL; c = c->next)
    {
        int fds[2] = {-1, -1};

        if (c->next != NULL && pipe(fds) == -1)
        {
            perror("pipe");
            break;
        }
        
        pid_t pid = fork();

        if (pid == -1)
        {
            perror("fork");
            if (fds[0] != -1) { close(fds[0]); close(fds[1]); }
            break;
        }

        if (pid == 0)                                   /* child */
        {
            if (prev_read != -1)
            {
                dup2(prev_read, STDIN_FILENO);
                close(prev_read);
            }

            if (fds[1] != -1)
            {
                dup2(fds[1], STDOUT_FILENO);
                close(fds[0]);
                close(fds[1]);
            }

            if (apply_redirs(c->redirs) == -1)
                _exit(1);

            for (int i = 0; g_builtin[i].builtin_name; i++)
                if (strcmp(g_builtin[i].builtin_name, c->argv[0]) == 0)
                {
                    int st = g_builtin[i].func(c->argv);
                    fflush(stdout);
                    _exit(st);
                }
            execvp(c->argv[0], c->argv);
            perror(c->argv[0]);
            _exit(127);
        }

        /* parent */
        if (prev_read != -1)
            close(prev_read);          /* done with the old read end */

        if (fds[1] != -1)
            close(fds[1]);             /* the child owns the write end now */

        prev_read = fds[0];            /* next command reads from here */
        last_pid  = pid;
        started++;
    }
    if (prev_read != -1)
        close(prev_read);              /* only left open if we broke out early */

    int result = 1;
    
    for (int i = 0; i < started; i++)
    {
        int   st;
        pid_t w = waitpid(-1, &st, 0);

        if (w == last_pid)
            result = decode_status(st);
    }
    return result;
}

static int mybash_launch(t_cmd *cmd)
{
    pid_t pid = fork();

    if (pid == 0)
    {
        if (apply_redirs(cmd->redirs) == -1)
            _exit(1);
        execvp(*cmd[0].argv, cmd->argv);
        perror(*cmd[0].argv);
        _exit(127);
    }

    if (pid > 0)
    {
        int status;
        if (waitpid(pid, &status, 0) == -1) { perror("waitpid"); return 1; }
        if (WIFEXITED(status))   return WEXITSTATUS(status);
        if (WIFSIGNALED(status)) return 128 + WTERMSIG(status);
    }
    else
    {
        perror("fork");
        return 1;
    }
    return 0;
}


// If it is built-in, call it directly. Otherwise, execvp.
int mybash_exec(t_cmd *cmd)
{
    if (!cmd || !cmd->argv || !cmd->argv[0])
        return 0;

    if (cmd->next != NULL)
        return run_pipeline(cmd);

    for (int i = 0; g_builtin[i].builtin_name; i++)
    {
        if (strcmp(g_builtin[i].builtin_name, cmd->argv[0]) == 0)
        {
            // handling builtins' redirections and sending to apply redirs
            int saved_in  = dup(STDIN_FILENO);
            int saved_out = dup(STDOUT_FILENO);
            int status;

            if (apply_redirs(cmd->redirs) == -1)
                status = 1;                              /* error already printed */
            else
                status = g_builtin[i].func(cmd->argv);

            fflush(stdout);
            dup2(saved_in,  STDIN_FILENO);   
            close(saved_in);
            dup2(saved_out, STDOUT_FILENO);

            close(saved_out);
            return status;
        }
    }
    return mybash_launch(cmd);
}

