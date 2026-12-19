#ifndef FRONT_H
#define FRONT_H
#include <stdio.h>

/* Character classes */
#define LETTER 0
#define DIGIT 1
#define UNKNOWN 99

/* Token codes */
#define BOOL_OR 2
#define BOOL_AND 3
#define BOOL_NOT 4
#define LESSER_OP 5
#define GREATER_OP 6
#define EQUAL_OP 7
#define NEQUAL_OP 8
#define LEQUAL_OP 9
#define IDENT 10
#define INT_LIT 11
#define GEQUAL_OP 12
#define SEMICOLON 13
#define LEFT_CBRACE 14
#define RIGHT_CBRACE 15
#define KEY_READ 16
#define KEY_PRINT 17
#define KEY_IF 18
#define KEY_ELIF 19
#define ASSIGN_OP 20
#define ADD_OP 21
#define SUB_OP 22
#define MULT_OP 23
#define DIV_OP 24
#define LEFT_PAREN 25
#define RIGHT_PAREN 26
#define MOD_OP 27
#define INC_OP 28
#define DEC_OP 29
#define FLOAT_LIT 30
#define KEY_ELSE 31
#define EOF_TOK 999
#define TOKEN_UNKNOWN 100

/* Lexer functions */
int lex(void);
void setInputFile(FILE *fp);

extern int nextToken;
extern int lineNo;
extern int tokenLineNo;
const char *tokenName(int token);

#endif
