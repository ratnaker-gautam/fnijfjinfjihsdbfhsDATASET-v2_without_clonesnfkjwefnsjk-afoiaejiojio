//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKEN_LENGTH 256

typedef struct Token {
    char value[MAX_TOKEN_LENGTH];
    enum { TOKEN_KEYWORD, TOKEN_IDENTIFIER, TOKEN_NUMBER, TOKEN_OPERATOR, TOKEN_SYMBOL } type;
} Token;

typedef struct LinkedList {
    Token token;
    struct LinkedList *next;
} LinkedList;

// Function prototypes
LinkedList* create_token_node(Token token);
void add_token(LinkedList **head, Token token);
void free_list(LinkedList *head);
void print_tokens(LinkedList *head);
void tokenize_line(const char *line, LinkedList **tokens);
int is_keyword(const char *str);
int is_operator(char ch);
int is_symbol(char ch);
int is_number(const char *str);

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    LinkedList *tokens = NULL;

    // Open the C source file
    file = fopen("test.c", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Tokenize each line
    while (fgets(line, sizeof(line), file)) {
        tokenize_line(line, &tokens);
    }

    fclose(file);

    // Print all tokens
    print_tokens(tokens);
    free_list(tokens);
    return EXIT_SUCCESS;
}

LinkedList* create_token_node(Token token) {
    LinkedList *node = malloc(sizeof(LinkedList));
    if (!node) {
        perror("Failed to allocate memory for token node");
        exit(EXIT_FAILURE);
    }
    node->token = token;
    node->next = NULL;
    return node;
}

void add_token(LinkedList **head, Token token) {
    LinkedList *new_node = create_token_node(token);
    new_node->next = *head;
    *head = new_node;
}

void free_list(LinkedList *head) {
    LinkedList *temp;
    while (head) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

void print_tokens(LinkedList *head) {
    printf("Tokens:\n");
    while (head) {
        printf("Value: %s, Type: %d\n", head->token.value, head->token.type);
        head = head->next;
    }
}

void tokenize_line(const char *line, LinkedList **tokens) {
    const char *delimiters = " \t\n";
    char *token_str = strtok((char *)line, delimiters);
    
    while (token_str != NULL) {
        Token token;
        strcpy(token.value, token_str);

        if (is_keyword(token.value)) {
            token.type = TOKEN_KEYWORD;
        } else if (is_number(token.value)) {
            token.type = TOKEN_NUMBER;
        } else if (is_operator(token.value[0])) {
            token.type = TOKEN_OPERATOR;
            token.value[1] = '\0'; // to treat single character as operator
        } else if (is_symbol(token.value[0])) {
            token.type = TOKEN_SYMBOL;
            token.value[1] = '\0'; // treat single character as symbol
        } else {
            token.type = TOKEN_IDENTIFIER;
        }

        add_token(tokens, token);
        token_str = strtok(NULL, delimiters);
    }
}

int is_keyword(const char *str) {
    const char *keywords[] = {"int", "return", "void", "if", "else", "for", "while", "break", "continue", "switch", "case", "default", "struct", "typedef", "enum", NULL};

    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(str, keywords[i]) == 0) {
            return 1; // Keyword found
        }
    }
    return 0; // Not a keyword
}

int is_operator(char ch) {
    char operators[] = {'+', '-', '*', '/', '=', '<', '>', '&', '|', '!', '%', '^', '\0'};
    for (int i = 0; operators[i] != '\0'; i++) {
        if (ch == operators[i]) {
            return 1; // Operator found
        }
    }
    return 0;
}

int is_symbol(char ch) {
    char symbols[] = {';', '{', '}', '(', ')', '[', ']', ',', '\0'};
    for (int i = 0; symbols[i] != '\0'; i++) {
        if (ch == symbols[i]) {
            return 1; // Symbol found
        }
    }
    return 0;
}

int is_number(const char *str) {
    while (*str) {
        if (!isdigit(*str)) {
            return 0; // Not a number
        }
        str++;
    }
    return 1; // String is a valid number
}