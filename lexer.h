#ifndef LEXER_H
#define LEXER_H

typedef struct {
  const char *source;
  char curr_char;
  int curr_pos;
} Lexer;

typedef enum {
  TOKEN_INT,
  TOKEN_NUM,
  TOKEN_CHAR,
  TOKEN_BOOL,
  TOKEN_LPAREN,
  TOKEN_RPAREN,
  TOKEN_LBRACE,
  TOKEN_RBRACE,
  TOKEN_SEMICOLON,
  TOKEN_EQUALS,
  TOKEN_EQUAL_EQUAL,
  TOKEN_PLUS,
  TOKEN_MINUS,
  TOKEN_MULTIPLY,
  TOKEN_DIVIDE,
  TOKEN_ID,
  TOKEN_IF,
  TOKEN_ELSE,
  TOKEN_FOR,
  TOKEN_WHILE,
  TOKEN_RETURN,
  TOKEN_EOF,
} TokenType;

typedef struct {
  TokenType TYPE;
  char *value;
} Token;

void lexer_init(Lexer *lex, const char *source);
char next_char(Lexer *lex);
char peek(Lexer *lex);
void skip_whitespace(Lexer *lex);
void fatal(char *message);
Token get_token(Lexer *lex);
#endif
