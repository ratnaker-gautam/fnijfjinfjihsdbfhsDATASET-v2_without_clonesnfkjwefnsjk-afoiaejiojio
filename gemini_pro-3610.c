//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: Claude Shannon
// Parsing Syntax in the Spirit of Claude Shannon

// A source of information
typedef struct {
    const char *buf;
    const char *cur;
    int len;
} Src;

// A token type
typedef enum {
    TOK_INT,
    TOK_STR,
    TOK_PLUS,
    TOK_MINUS,
    TOK_MUL,
    TOK_DIV,
    TOK_LPAR,
    TOK_RPAR,
    TOK_EOF,
} TokType;

// A token
typedef struct {
    TokType type;
    const char *start;
    const char *end;
} Tok;

// Peek at the next character
#define peek() (*src->cur)

// Consume the next character
#define advance() (src->cur++)

// Match a character
#define match(c) (peek() == c)

// Skip whitespace
static void skip_ws(Src *src) {
    while (match(' ')) advance();
}

// Parse an integer
static Tok parse_int(Src *src) {
    const char *start = src->cur;
    while (match('0') || match('1') || match('2') || match('3') || match('4') || match('5') || match('6') || match('7') || match('8') || match('9')) advance();
    return (Tok){ .type = TOK_INT, .start = start, .end = src->cur };
}

// Parse a string
static Tok parse_str(Src *src) {
    const char *start = src->cur;
    advance(); // Consume the opening quote
    while (!match('"')) advance();
    advance(); // Consume the closing quote
    return (Tok){ .type = TOK_STR, .start = start, .end = src->cur };
}

// Parse a token
static Tok next_tok(Src *src) {
    skip_ws(src);

    if (src->cur >= src->buf + src->len) return (Tok){ .type = TOK_EOF };

    Tok tok = { .start = src->cur };

    if (match('(')) {
        advance();
        tok.type = TOK_LPAR;
    } else if (match(')')) {
        advance();
        tok.type = TOK_RPAR;
    } else if (match('+')) {
        advance();
        tok.type = TOK_PLUS;
    } else if (match('-')) {
        advance();
        tok.type = TOK_MINUS;
    } else if (match('*')) {
        advance();
        tok.type = TOK_MUL;
    } else if (match('/')) {
        advance();
        tok.type = TOK_DIV;
    } else if (match('"')) {
        return parse_str(src);
    } else if (match('0') || match('1') || match('2') || match('3') || match('4') || match('5') || match('6') || match('7') || match('8') || match('9')) {
        return parse_int(src);
    } else {
        tok.type = TOK_EOF;
    }

    tok.end = src->cur;

    return tok;
}

// Parse an expression
static int parse_expr(Src *src) {
    Tok tok = next_tok(src);

    if (tok.type == TOK_INT) {
        return atoi(tok.start);
    } else if (tok.type == TOK_LPAR) {
        int val = parse_expr(src);
        tok = next_tok(src); // Consume the closing parenthesis
        return val;
    } else if (tok.type == TOK_PLUS) {
        return parse_expr(src) + parse_expr(src);
    } else if (tok.type == TOK_MINUS) {
        return parse_expr(src) - parse_expr(src);
    } else if (tok.type == TOK_MUL) {
        return parse_expr(src) * parse_expr(src);
    } else if (tok.type == TOK_DIV) {
        return parse_expr(src) / parse_expr(src);
    } else {
        // Error handling
    }
}

// Entry point
int main() {
    // Input source
    const char *input = "((1 + 2) - (3 * 4))";
    Src src = { .buf = input, .cur = input, .len = strlen(input) };

    printf("Expression: %s\n", input);

    // Parse and print the result
    printf("Result: %d\n", parse_expr(&src));

    return 0;
}