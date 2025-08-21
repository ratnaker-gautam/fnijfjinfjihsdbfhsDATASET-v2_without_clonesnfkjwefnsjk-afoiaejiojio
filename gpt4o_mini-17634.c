//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Token {
    char *type;
    char *value;
} Token;

typedef struct Node {
    char *type;
    struct Node *left;
    struct Node *right;
} Node;

char *keywords[] = {
    "int", "float", "return", "if", "else", "for", "while", "void", "switch", "case", NULL
};

char *operators[] = {
    "+", "-", "*", "/", "=", "==", "!=", "<", ">", "<=", ">=", NULL
};

int is_keyword(char *word) {
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_operator(char *op) {
    for (int i = 0; operators[i] != NULL; i++) {
        if (strcmp(op, operators[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

Token *create_token(char *type, char *value) {
    Token *token = (Token *)malloc(sizeof(Token));
    token->type = strdup(type);
    token->value = strdup(value);
    return token;
}

void free_token(Token *token) {
    free(token->type);
    free(token->value);
    free(token);
}

Node *create_node(char *type, Node *left, Node *right) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->type = strdup(type);
    node->left = left;
    node->right = right;
    return node;
}

void free_node(Node *node) {
    if (node != NULL) {
        free(node->type);
        free_node(node->left);
        free_node(node->right);
        free(node);
    }
}

void print_token(Token *token) {
    printf("Token type: %s, value: %s\n", token->type, token->value);
}

void print_tree(Node *node, int depth) {
    if (node == NULL) return;
    for (int i = 0; i < depth; i++) printf("  ");
    printf("Node type: %s\n", node->type);
    print_tree(node->left, depth + 1);
    print_tree(node->right, depth + 1);
}

Token **tokenize(const char *source, int *num_tokens) {
    char *buffer = strdup(source);
    Token **tokens = (Token **)malloc(sizeof(Token *) * 100);
    int count = 0;

    char *token = strtok(buffer, " \n\t");
    while (token != NULL) {
        if (is_keyword(token)) {
            tokens[count++] = create_token("keyword", token);
        } else if (is_operator(token)) {
            tokens[count++] = create_token("operator", token);
        } else {
            tokens[count++] = create_token("identifier", token);
        }
        token = strtok(NULL, " \n\t");
    }

    free(buffer);
    *num_tokens = count;
    return tokens;
}

Node *parse_expression(Token **tokens, int *index) {
    Token *current = tokens[*index];
    
    if (strcmp(current->type, "identifier") == 0 || strcmp(current->type, "number") == 0) {
        (*index)++;
        return create_node(current->type, NULL, NULL);
    } else if (strcmp(current->type, "operator") == 0) {
        Node *node = create_node(current->value, NULL, NULL);
        (*index)++;
        node->left = parse_expression(tokens, index);
        node->right = parse_expression(tokens, index);
        return node;
    }
    return NULL;
}

Node *parse(Token **tokens, int num_tokens) {
    int index = 0;
    return parse_expression(tokens, &index);
}

int main() {
    const char *source_code = "int a = 5 + 10;\nfloat b = a / 2.0;\nreturn b;";
    
    int num_tokens;
    Token **tokens = tokenize(source_code, &num_tokens);

    for (int i = 0; i < num_tokens; i++) {
        print_token(tokens[i]);
    }

    Node *syntax_tree = parse(tokens, num_tokens);
    printf("\nSyntax Tree Structure:\n");
    print_tree(syntax_tree, 0);

    for (int i = 0; i < num_tokens; i++) {
        free_token(tokens[i]);
    }
    free(tokens);
    free_node(syntax_tree);

    return 0;
}