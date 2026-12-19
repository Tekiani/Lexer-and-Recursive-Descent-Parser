/**
 * This the example lexical analyzer code in pages 173 - 177 of the
 * textbook,
 *
 * Sebesta, R. W. (2012). Concepts of Programming Languages. 
 * Pearson, 10th edition.
 *
 */
/* front.c - a lexical analyzer system for simple arithmetic expressions */
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#include "front.h"
#include "parser.h"

/* Global Variables */
int lineNo = 1;
int nextToken;
int tokenLineNo = 1;

/* Local Variables */
static int charClass;
char lexeme[100];
static int nextChar;
static int lexLen;
static FILE *in_fp = NULL;

/* Local Function declarations */
static void addChar();
static void getChar();
static void getNonBlank();
static int lookup(char ch);

void setInputFile(FILE *fp) {
    in_fp = fp;
    lineNo = 1;
    tokenLineNo = 1;
}

/******************************************************/
/* main driver */
/******************************************************/
int main(int argc, char *argv[])
{
    if (argc < 2) {
        fprintf(stderr, "ERROR - no input file provided\n");
        return 2;  // exit code 2: no input file
    }

    const char *input_file = argv[1];
    in_fp = fopen(input_file, "r");
    if (!in_fp) {
        fprintf(stderr, "ERROR - cannot open %s\n", input_file);
        return 3;
    }

    /* Prime the lexer */
    getChar();
    printf("Cooke Parser :: Student ID\n");
    lex();
    programming();

    if (nextToken == EOF_TOK) {
        printf("Syntax Validated\n");
        fclose(in_fp);
        return 0;
    } else {
        printf(
            "Error encounter on line %d: The next lexeme was %s and the next token was %s\n",
            tokenLineNo, lexeme, tokenName(nextToken));
        fclose(in_fp);
        return 1;
    }
}


/*****************************************************/
/* lookup - lookup operators and parentheses */
static int lookup(char ch) {
    switch (ch) {
        case '(': addChar(); nextToken = LEFT_PAREN; getChar(); break;
        case ')': addChar(); nextToken = RIGHT_PAREN; getChar(); break;
        case '+':
            addChar(); getChar();
            if (nextChar == '+') { addChar(); nextToken = INC_OP; getChar(); }
            else nextToken = ADD_OP;
            break;
        case '-':
            addChar(); getChar();
            if (nextChar == '-') { addChar(); nextToken = DEC_OP; getChar(); }
            else nextToken = SUB_OP;
            break;
        case '*': addChar(); nextToken = MULT_OP; getChar(); break;
        case '/': addChar(); nextToken = DIV_OP; getChar(); break;
        case '%': addChar(); nextToken = MOD_OP; getChar(); break;
        case ';': addChar(); nextToken = SEMICOLON; getChar(); break;
        case '{': addChar(); nextToken = LEFT_CBRACE; getChar(); break;
        case '}': addChar(); nextToken = RIGHT_CBRACE; getChar(); break;
        case '=':
            addChar(); getChar();
            if (nextChar == '=') { addChar(); nextToken = EQUAL_OP; getChar(); }
            else nextToken = ASSIGN_OP;
            break;
        case '!':
            addChar(); getChar();
            if (nextChar == '=') { addChar(); nextToken = NEQUAL_OP; getChar(); }
            else nextToken = BOOL_NOT;
            break;
        case '<':
            addChar(); getChar();
            if (nextChar == '=') { addChar(); nextToken = LEQUAL_OP; getChar(); }
            else nextToken = LESSER_OP;
            break;
        case '>':
            addChar(); getChar();
            if (nextChar == '=') { addChar(); nextToken = GEQUAL_OP; getChar(); }
            else nextToken = GREATER_OP;
            break;
        default:
            addChar();
            nextToken = TOKEN_UNKNOWN;
            fprintf(stderr,
                    "Lexical Error on line %d: Unknown symbol '%s'\n",
                    lineNo, lexeme);
            exit(1);
    }

    return nextToken;
}

/*****************************************************/
/* addChar - add nextChar to lexeme */
static void addChar() {
    if (lexLen <= 98) {
        lexeme[lexLen++] = (char)nextChar;
        lexeme[lexLen] = 0;
    } else {
        printf("Error - lexeme is too long\n");
    }
}

/*****************************************************/
/* getChar - get next character and determine charClass */
static void getChar() {
    if (!in_fp) return;
    nextChar = getc(in_fp);
    if (nextChar == '\n') lineNo++;
    if (nextChar == EOF) {
        charClass = -1;
    } else if (isalpha((unsigned char)nextChar) || nextChar == '_') {
        charClass = LETTER;
    } else if (isdigit((unsigned char)nextChar)) {
        charClass = DIGIT;
    } else {
        charClass = UNKNOWN;
    }
}

/*****************************************************/
/* getNonBlank - skip whitespace */
static void getNonBlank() {
    while (nextChar != EOF && isspace((unsigned char)nextChar)) getChar();
}

/*****************************************************/
/* lex - lexical analyzer */
int lex() {
    lexLen = 0;
    lexeme[0] = 0;

    getNonBlank();
    tokenLineNo = lineNo; 
    if (nextChar == EOF) {
        nextToken = EOF_TOK;
        strcpy(lexeme, "EOF");
        return nextToken;
    }

    charClass = (isalpha((unsigned char)nextChar) || nextChar == '_') ? LETTER :
                (isdigit((unsigned char)nextChar) ? DIGIT : UNKNOWN);

    /* Identifier or keyword */
    if (charClass == LETTER) {
        addChar();
        getChar();
        while (nextChar != EOF && (isalpha((unsigned char)nextChar) ||
                                   isdigit((unsigned char)nextChar) ||
                                   nextChar == '_')) {
            addChar();
            getChar();
        }

        char temp[100];
        for (int i = 0; i < lexLen; ++i)
            temp[i] = (char)tolower((unsigned char)lexeme[i]);
        temp[lexLen] = '\0';

        if (strcmp(temp, "if") == 0) nextToken = KEY_IF;
        else if (strcmp(temp, "else") == 0) nextToken = KEY_ELSE;
        else if (strcmp(temp, "elif") == 0) nextToken = KEY_ELIF;
        else if (strcmp(temp, "read") == 0) nextToken = KEY_READ;
        else if (strcmp(temp, "print") == 0) nextToken = KEY_PRINT;
        else if (strcmp(temp, "or") == 0) nextToken = BOOL_OR;
        else if (strcmp(temp, "and") == 0) nextToken = BOOL_AND;
        else nextToken = IDENT;
        return nextToken;
    }

    if (charClass == DIGIT || (charClass == UNKNOWN && nextChar == '.')) {
        int hasDigitsBeforeDot = 0;
        int hasDot = 0;

        while (isdigit((unsigned char)nextChar)) {
            addChar();
            getChar();
            hasDigitsBeforeDot = 1;
        }

        if (nextChar == '.') {
            addChar();
            getChar();
            hasDot = 1;
        }

        int hasDigitsAfterDot = 0;
        while (isdigit((unsigned char)nextChar)) {
            addChar();
            getChar();
            hasDigitsAfterDot = 1;
        }

        if (hasDot && (hasDigitsBeforeDot || hasDigitsAfterDot)) {
            nextToken = FLOAT_LIT;
        } else if (!hasDot && hasDigitsBeforeDot) {
            nextToken = INT_LIT;
        } else {
            nextToken = TOKEN_UNKNOWN;
            fprintf(stderr,
                    "Lexical Error on line %d: Unknown symbol '%s'\n",
                    lineNo, lexeme);
            exit(1);
        }
        return nextToken;
    }

   
    if (charClass == UNKNOWN) {
        lookup(nextChar);
        return nextToken;
    }

    nextToken = EOF_TOK;
    strcpy(lexeme, "EOF");
    return nextToken;
}

/*****************************************************/
/* tokenName - map token code to string */
const char *tokenName(int token) {
    switch (token) {
        case IDENT: return "IDENT";
        case INT_LIT: return "INT_LIT";
        case FLOAT_LIT: return "FLOAT_LIT";
        case ASSIGN_OP: return "ASSIGN_OP";
        case SEMICOLON: return "SEMICOLON";
        case LEFT_PAREN: return "LEFT_PAREN";
        case RIGHT_PAREN: return "RIGHT_PAREN";
        case LEFT_CBRACE: return "LEFT_CBRACE";
        case RIGHT_CBRACE: return "RIGHT_CBRACE";
        case ADD_OP: return "ADD_OP";
        case SUB_OP: return "SUB_OP";
        case MULT_OP: return "MULT_OP";
        case DIV_OP: return "DIV_OP";
        case MOD_OP: return "MOD_OP";
        case EQUAL_OP: return "EQUAL_OP";
        case NEQUAL_OP: return "NEQUAL_OP";
        case KEY_IF: return "KEY_IF";
        case KEY_ELSE: return "KEY_ELSE";
        case KEY_ELIF: return "KEY_ELIF";
        case KEY_READ: return "KEY_READ";
        case KEY_PRINT: return "KEY_PRINT";
        case LESSER_OP: return "LESSER_OP";
        case LEQUAL_OP: return "LEQUAL_OP";
        case GREATER_OP: return "GREATER_OP";
        case GEQUAL_OP: return "GEQUAL_OP";
        case INC_OP: return "INC_OP";
        case DEC_OP: return "DEC_OP";
        case BOOL_AND: return "BOOL_AND";
        case BOOL_OR: return "BOOL_OR";
        case BOOL_NOT: return "BOOL_NOT";
        case TOKEN_UNKNOWN: return "UNKNOWN";
        case EOF_TOK: return "EOF";
        default: return "UNKNOWN";
    }
}
