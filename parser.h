#ifndef PARSER_H
#define PARSER_H

void programming();
void statement();
void optional_else();
void expr();
void term();
void factor();
void cond_expr();
void and_expr();
void rel_expr();

extern int nextToken;
extern int lineNo;
extern char lexeme[100];

const char *tokenName(int token);

#endif
