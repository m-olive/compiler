#include "lexer.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void lexer_init(Lexer *lex, const char *source) {
  lex->source = source;
  lex->curr_char = lex->source[0];
  lex->curr_pos = 0;
}

char next_char(Lexer *lex) {
  if (lex->source[lex->curr_pos] == '\0')
    return '\0';

  lex->curr_char = lex->source[++lex->curr_pos];
  return lex->curr_char;
}

char peek(Lexer *lex) {
  return (lex->curr_char != '\0') ? lex->source[lex->curr_pos + 1] : '\0';
}

void skip_whitespace(Lexer *lex) {
  while (lex->curr_char != '\0') {
    char c = lex->curr_char;
    if (c == ' ' || c == '\r' || c == '\t' || c == '\n')
      next_char(lex);
    else
      return;
  }
}

void fatal(char *message) {
  fprintf(stderr, "%s", message);
  exit(EXIT_FAILURE);
}

Token get_token(Lexer *lex) {
  skip_whitespace(lex);
  Token tok;
  switch (lex->curr_char) {
  case '(':
    tok.TYPE = TOKEN_LPAREN;
    tok.value = NULL;
    next_char(lex);
    break;
  case ')':
    tok.TYPE = TOKEN_RPAREN;
    tok.value = NULL;
    next_char(lex);
    break;
  case ';':
    tok.TYPE = TOKEN_SEMICOLON;
    tok.value = NULL;
    next_char(lex);
    break;
  case '=':
    if (peek(lex) == '=') {
      tok.TYPE = TOKEN_EQUAL_EQUAL;
      next_char(lex);
    } else
      tok.TYPE = TOKEN_EQUALS;
    tok.value = NULL;
    next_char(lex);
    break;
  case '{':
    tok.TYPE = TOKEN_LBRACE;
    tok.value = NULL;
    next_char(lex);
    break;
  case '}':
    tok.TYPE = TOKEN_RBRACE;
    tok.value = NULL;
    next_char(lex);
    break;
  case '+':
    tok.TYPE = TOKEN_PLUS;
    tok.value = NULL;
    next_char(lex);
    break;
  case '-':
    tok.TYPE = TOKEN_MINUS;
    tok.value = NULL;
    next_char(lex);
    break;
  case '*':
    tok.TYPE = TOKEN_MULTIPLY;
    tok.value = NULL;
    next_char(lex);
    break;
  case '/':
    tok.TYPE = TOKEN_DIVIDE;
    tok.value = NULL;
    next_char(lex);
    break;
  case '\0':
    tok.TYPE = TOKEN_EOF;
    tok.value = NULL;
    break;

  default:
    if (isalpha(lex->curr_char)) {
      char *buf = malloc(strlen(lex->source) + 1), *p = buf;
      *buf = lex->curr_char;
      buf++;
      while (isalnum(next_char(lex)))
        *buf++ = lex->curr_char;

      *buf = '\0';
      if (strcmp(p, "int") == 0)
        tok.TYPE = TOKEN_INT;
      else if (strcmp(p, "return") == 0)
        tok.TYPE = TOKEN_RETURN;
      else if (strcmp(p, "if") == 0)
        tok.TYPE = TOKEN_IF;
      else if (strcmp(p, "else") == 0)
        tok.TYPE = TOKEN_ELSE;
      else if (strcmp(p, "while") == 0)
        tok.TYPE = TOKEN_WHILE;
      else if (strcmp(p, "for") == 0)
        tok.TYPE = TOKEN_FOR;
      else if (strcmp(p, "true") == 0 || strcmp(p, "false") == 0)
        tok.TYPE = TOKEN_BOOL;
      else
        tok.TYPE = TOKEN_ID;
      tok.value = p;
    } else if (isdigit(lex->curr_char)) {
      char *buf = malloc(strlen(lex->source) + 1), *p = buf;
      *buf = lex->curr_char;
      buf++;
      while (isdigit(next_char(lex)))
        *buf++ = lex->curr_char;

      *buf = '\0';
      tok.TYPE = TOKEN_NUM;
      tok.value = p;
    }
    break;
  }
  return tok;
}
