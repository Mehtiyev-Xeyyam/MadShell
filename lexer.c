#include "lexer.h"
#include "main.h"
#include <ctype.h>
#include <string.h>

static void free_partial(t_Token *tokens, size_t count)
{
    for (size_t k = 0; k < count; k++)
        free(tokens[k].value);
    free(tokens);
}

t_Token *tokenize(const char *line)
{
    size_t i = 0;
    size_t count = 0;
    size_t capacity = 256;
    t_Token *tokens = malloc(capacity * sizeof(*tokens));

    if (tokens == NULL)
    {
        perror(RED"malloc Err (os problem)"RST);
        return NULL;
    }

    while (line[i] != '\0')
    {
         // Extending if is too big
        if (count + 1 >= capacity)
        {
            size_t   newcap = capacity * 2;
            t_Token *tmp = realloc(tokens, newcap * sizeof(*tokens));
            if (tmp == NULL)
            {
                free_partial(tokens, count);   /* see below */
                perror(RED"Realloc Err (os problem)"RST);
                return NULL;
            }
            tokens = tmp;
            capacity = newcap;
        }

        // Cases
        switch (line[i])
        {
            case ' ' :
            case '\t':
            case '\n':
                i++;
                break;


            case '|':
                if (line[i + 1] == '|')
                {
                    tokens[count].type = TOKEN_OR;
                    i += 2;
                }
                else if (line[i + 1] == '&') 
                {
                    tokens[count].type = TOKEN_PIPERR;
                    i += 2;
                }
                else
                {
                    tokens[count].type = TOKEN_PIPE;
                    i += 1;
                }
                tokens[count].value = NULL;
                count++;
                break;


            case '&':
                if (line[i + 1] == '&') 
                {
                    tokens[count].type = TOKEN_AND;
                    i += 2;
                }
                else 
                {
                    tokens[count].type = TOKEN_BG;
                    i += 1;
                }
                tokens[count].value = NULL;
                count++;
                break;


            case '!':
                tokens[count].type = TOKEN_BANG;
                tokens[count].value = NULL;
                i += 1;
                count++;
                break;


            case '#':
                while (line[i] != '\0' && line[i] != '\n')
                    i++;
                break;


            case ';':
                if (line[i + 1] == ';') 
                {
                    tokens[count].type = TOKEN_DSCL;
                    i += 2;
                }
                else 
                {
                    tokens[count].type = TOKEN_SCL;
                    i += 1;
                }
                tokens[count].value = NULL;
                count++;
                break;


            case '(':
                tokens[count].type = TOKEN_LPAREN;
                tokens[count].value = NULL;
                i += 1;
                count++;
                break;


            case ')':
                tokens[count].type = TOKEN_RPAREN;
                tokens[count].value = NULL;
                i += 1;
                count++;
                break;


            case '<': //<

                if (line[i + 1] == '<') // <<
                {
                    if (line[i + 2] == '<') // <<<
                    {
                        tokens[count].type = TOKEN_HERE_STRING;
                        i += 3;
                    }

                    else if (line[i + 2] == '-') // <<-
                    {
                        tokens[count].type = TOKEN_HERE_DOC_DASH;
                        i += 3;
                    }
                    else // <<
                    {
                        tokens[count].type = TOKEN_HERE_DOC;
                        i+=2;
                    }
                }

                else if (line[i + 1] == '>') // <>
                {
                    tokens[count].type = TOKEN_REDIR_RDWR;
                    i += 2;
                }

                else if (line[i + 1] == '&') // <&
                {
                    tokens[count].type = TOKEN_REDIR_FD_IN;
                    i += 2;
                }

                else // <
                {
                    tokens[count].type = TOKEN_REDIRIN;
                    i += 1;
                }

                tokens[count].value = NULL;
                count++;
                break;


            case '>': //>

                if (line[i + 1] == '>') // >>
                {

                    tokens[count].type = TOKEN_REDIR_APPEND;
                    i+=2;
                }

                else if (line[i + 1] == '&') // >&
                {
                    tokens[count].type = TOKEN_REDIR_FD_OUT;
                    i += 2;
                }

                else if (line[i + 1] == '|') // >| 
                {
                    tokens[count].type = TOKEN_REDIR_CLOBBER;
                    i += 2;
                }

                else // >
                {
                    tokens[count].type = TOKEN_REDIROUT;
                    i += 1;
                }

                tokens[count].value = NULL;
                count++;
                break;



            default:
            {
                // Handling word (with quotes)
                size_t cap  = strlen(line + i) + 1;
                char  *word = malloc(cap);
                size_t len  = 0;
                char   q    = 0;            // 0 = outside quotes, else ' or "

                if (word == NULL)
                {
                    perror(RED"malloc Err (os problem)"RST);
                    free_partial(tokens, count);
                    return NULL;
                }

                while (line[i] != '\0')
                {
                    if (q == 0)
                    {
                        if (isspace((unsigned char)line[i]) || strchr("|<>&;()", line[i]))
                            break;                  // the word ends here
                        if (line[i] == '\'' || line[i] == '"')
                        {
                            q = line[i];            // enter quotes, drop the quote char
                            i++;
                            continue;
                        }
                    }
                    else if (line[i] == q)
                    {
                        q = 0;                      // leave quotes, drop the quote char
                        i++;
                        continue;
                    }
                    word[len++] = line[i++];        // ordinary character: keep it
                }

                if (q != 0)
                {
                    fprintf(stderr, "mysh: unterminated quote\n");
                    free(word);
                    free_partial(tokens, count);
                    return NULL;
                }

                word[len] = '\0';

                tokens[count].type  = TOKEN_WORD;
                tokens[count].value = word;
                count++;
                break;
            }
        }
    }

    tokens[count].type = TOKEN_EOF;
    tokens[count].value = NULL;
    return tokens;
}

void free_tokens(t_Token *tokens)
{
    if (tokens == NULL)
        return;
    for (size_t k = 0; tokens[k].type != TOKEN_EOF; k++)
        free(tokens[k].value);
    free(tokens);
}

