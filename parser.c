#include "parser.h"
#include "lexer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *token_text(Token_type t)
{
    switch (t)
    {
        case TOKEN_PIPE:         return "|";
        case TOKEN_REDIRIN:      return "<";
        case TOKEN_REDIROUT:     return ">";
        case TOKEN_REDIR_APPEND: return ">>";
        case TOKEN_EOF:          return "newline";
        default:                 return "?";
    }
}

void free_cmd(t_cmd *cmd)
{
    if (cmd == NULL)
        return;
    if (cmd->argv != NULL)
    {
        for (size_t k = 0; cmd->argv[k] != NULL; k++)
            free(cmd->argv[k]);
        free(cmd->argv);
    }
    while (cmd->redirs != NULL)
    {
        t_redir *next = cmd->redirs->next;
        free(cmd->redirs->target);
        free(cmd->redirs);
        cmd->redirs = next;
    }
    free(cmd);
}

/* Appends one redirection at the END of the list, so order is preserved. */
static int add_redir(t_cmd *cmd, Token_type type, const char *target)
{
    t_redir *r = malloc(sizeof(*r));

    if (r == NULL)
        return -1;
    r->type   = type;
    r->target = strdup(target);
    r->next   = NULL;

    if (r->target == NULL)
    {
        free(r);
        return -1;
    }

    if (cmd->redirs == NULL)
        cmd->redirs = r;

    else
    {
        t_redir *last = cmd->redirs;
        while (last->next != NULL)
            last = last->next;
        last->next = r;
    }

    return 0;
}


static t_cmd *parse_one(const t_Token *tokens, size_t *k)
{
    size_t n = 0;
    size_t argc = 0;

    while (tokens[*k + n].type != TOKEN_EOF && tokens[*k + n].type != TOKEN_PIPE)
        n++;                                      /* tokens in this segment */

    t_cmd *cmd = calloc(1, sizeof(*cmd));

    if (cmd == NULL)
        return perror("calloc"), NULL;
    
    cmd->argv = calloc(n + 1, sizeof(*cmd->argv));

    if (cmd->argv == NULL)
    {
        perror("calloc");
        free_cmd(cmd);
        return NULL;
    }

    while (tokens[*k].type != TOKEN_EOF && tokens[*k].type != TOKEN_PIPE)
    {
        Token_type t = tokens[*k].type;

        if (t == TOKEN_WORD)
        {
            cmd->argv[argc] = strdup(tokens[*k].value);
            if (cmd->argv[argc] == NULL)
            {
                perror("strdup");
                free_cmd(cmd);
                return NULL;
            }
            argc++;
        }
        else if (t == TOKEN_REDIRIN || t == TOKEN_REDIROUT || t == TOKEN_REDIR_APPEND)
        {
            if (tokens[*k + 1].type != TOKEN_WORD)
            {
                fprintf(stderr, "mysh: syntax error near unexpected token `%s'\n",
                        token_text(tokens[*k + 1].type));
                free_cmd(cmd);
                return NULL;
            }
            if (add_redir(cmd, t, tokens[*k + 1].value) == -1)
            {
                perror("malloc");
                free_cmd(cmd);
                return NULL;
            }
            (*k)++;                               /* skip the filename */
        }
        else
        {
            fprintf(stderr, "mysh: syntax not supported yet\n");
            free_cmd(cmd);
            return NULL;
        }
        (*k)++;
    }
    if (argc == 0)
    {
        fprintf(stderr, "mysh: syntax error near unexpected token `%s'\n",
                token_text(tokens[*k].type));
        free_cmd(cmd);
        return NULL;
    }
    return cmd;
}

t_cmd *parse(const t_Token *tokens)
{
    t_cmd  *head = NULL;
    t_cmd  *tail = NULL;
    size_t  k = 0;

    if (tokens[0].type == TOKEN_EOF)
        return NULL;                              /* empty line */

    while (1)
    {
        t_cmd *c = parse_one(tokens, &k);

        if (c == NULL)
        {
            free_cmd(head);                       /* free the ones already built */
            return NULL;
        }
        if (head == NULL)
            head = c;
        else
            tail->next = c;
        tail = c;

        if (tokens[k].type == TOKEN_EOF)
            break;
        k++;                                      /* step over the PIPE */
    }
    return head;
}


