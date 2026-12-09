#ifndef PARSER_H
#define PARSER_H
#include "lexer.h"

typedef struct s_redir
{
    Token_type       type;     /* TOKEN_REDIROUT and TOKEN_REDIRIN for now */
    char            *target;   /* strdup'd filename */
    struct s_redir  *next;
} t_redir;

typedef struct s_cmd
{
    char          **argv;     /* NULL-terminated, every string malloc'd */
    t_redir        *redirs;
    struct s_cmd   *next;     /* unused until pipes; keep it NULL */
} t_cmd;


t_cmd *parse(const t_Token *tokens);
void   free_cmd(t_cmd *cmd);


#endif