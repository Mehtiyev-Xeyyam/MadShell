#ifndef LEXER_H
#define LEXER_H

typedef enum {
    // Structural
    TOKEN_EOF,
    TOKEN_WORD,
    TOKEN_NEWLINE,
    TOKEN_COMMENT,       // # (only at word start)

    // Control operators
    TOKEN_PIPE,          // |
    TOKEN_OR,            // ||
    TOKEN_AND,           // &&
    TOKEN_BG,            // &
    TOKEN_SCL,           // ;
    TOKEN_DSCL,          // ;;
    TOKEN_PIPERR,        // |&
    TOKEN_LPAREN,        // (
    TOKEN_RPAREN,        // )
    TOKEN_LBRACE,        // {
    TOKEN_RBRACE,        // }
    TOKEN_BANG,          // !

    // Redirection operators
    TOKEN_REDIRIN,       // <
    TOKEN_REDIROUT,      // >
    TOKEN_REDIR_APPEND,  // >>
    TOKEN_HERE_DOC,      // <<
    TOKEN_HERE_DOC_DASH, // <<-
    TOKEN_HERE_STRING,   // <<<
    TOKEN_REDIR_FD_IN,   // <&
    TOKEN_REDIR_FD_OUT,  // >&
    TOKEN_REDIR_CLOBBER, // >|
    TOKEN_REDIR_RDWR,    // <>

    // Reserved words (context-dependent, only when unquoted & in position)
    TOKEN_RESERVED,      // if, then, else, fi, for, while, until, do, done, case, esac, in, select, function, time, coproc, [[, ]]

} Token_type;   

typedef struct
{
    char* value;
    Token_type type;
} t_Token;

void free_tokens(t_Token *tokens);
t_Token *tokenize(const char *line);


#endif