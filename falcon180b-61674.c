//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100

typedef struct {
    char *name;
    char *value;
} token_t;

token_t tokens[MAX_TOKENS];
int num_tokens = 0;

void add_token(char *name, char *value) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: too many tokens.\n");
        exit(1);
    }
    
    tokens[num_tokens].name = strdup(name);
    tokens[num_tokens].value = strdup(value);
    num_tokens++;
}

void print_tokens() {
    for (int i = 0; i < num_tokens; i++) {
        printf("%s: %s\n", tokens[i].name, tokens[i].value);
    }
}

char *get_token_value(char *name) {
    for (int i = 0; i < num_tokens; i++) {
        if (strcmp(tokens[i].name, name) == 0) {
            return tokens[i].value;
        }
    }
    return NULL;
}

int main() {
    char line[1024];
    char *name, *value;
    
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        name = strtok(line, ":");
        value = strtok(NULL, ":");
        
        if (name == NULL || value == NULL) {
            printf("Error: invalid input.\n");
            continue;
        }
        
        add_token(name, value);
    }
    
    print_tokens();
    
    return 0;
}