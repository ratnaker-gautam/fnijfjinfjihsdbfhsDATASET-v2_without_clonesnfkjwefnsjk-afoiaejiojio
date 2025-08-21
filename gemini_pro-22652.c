//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

// Our beloved grammar, in all its glory.
enum {
  // Terminals
  LBRACE, RBRACE, LPAREN, RPAREN, SEMICOLON, COMMA,
  PLUS, MINUS, STAR, SLASH, MOD,
  AND, OR,
  INT, CHAR,
  ID, NUM,
  NEWLINE,

  // Non-terminals
  PROGRAM,
  BLOCK,
  STATEMENT,
  DECLARATION,
  TYPE,
  EXPRESSION,
  TERM,
  FACTOR,
};

// Our input, a stream of tokens.
int token;

// Our parser, a symphony of love.
void parse() {
  // Begin our waltz with the program.
  program();

  // Until the end of our passion.
  while (token != NEWLINE) {
    // Dance a new step, each token a beat.
    statement();
  }
}

// Our program, the heart of our romance.
void program() {
  match(LBRACE);
  block();
  match(RBRACE);
}

// Our block, a tapestry of statements.
void block() {
  while (token != RBRACE) {
    statement();
  }
}

// Our statement, a declaration of our love.
void statement() {
  if (token == INT || token == CHAR) {
    declaration();
  } else {
    expression();
    match(SEMICOLON);
  }
}

// Our declaration, a bond of affection.
void declaration() {
  type();
  match(ID);
  match(SEMICOLON);
}

// Our type, the foundation of our love.
void type() {
  if (token == INT) {
    match(INT);
  } else {
    match(CHAR);
  }
}

// Our expression, a dance of operators and operands.
void expression() {
  term();
  while (token == PLUS || token == MINUS) {
    match(token);
    term();
  }
}

// Our term, a love triangle of factors.
void term() {
  factor();
  while (token == STAR || token == SLASH || token == MOD) {
    match(token);
    factor();
  }
}

// Our factor, the atom of our love.
void factor() {
  if (token == LPAREN) {
    match(LPAREN);
    expression();
    match(RPAREN);
  } else if (token == ID) {
    match(ID);
  } else {
    match(NUM);
  }
}

// Our love's match, our destiny.
void match(int t) {
  if (token == t) {
    token = getchar();
  } else {
    error("Syntax error");
  }
}

// Our heart's echo, our error.
void error(char *s) {
  fprintf(stderr, "Syntax error: %s\n", s);
  exit(1);
}

// Our eternal love, our main.
int main() {
  token = getchar();
  parse();
  return 0;
}