//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100

typedef struct {
    char *name;
    char *value;
} word_t;

word_t words[MAX_WORDS];
int num_words = 0;

void add_word(char *name, char *value) {
    if (num_words >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        return;
    }
    words[num_words].name = strdup(name);
    words[num_words].value = strdup(value);
    num_words++;
}

void print_words() {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %s\n", words[i].name, words[i].value);
    }
}

int main() {
    char line[1024];
    char *token;
    char *name = NULL;
    char *value = NULL;

    while (fgets(line, sizeof(line), stdin)!= NULL) {
        token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }
        if (name!= NULL) {
            add_word(name, value);
            name = NULL;
            value = NULL;
        }
        if (strcmp(token, "Name") == 0) {
            name = strdup(token);
        } else if (strcmp(token, "Value") == 0) {
            value = strdup(token);
        }
    }

    if (name!= NULL) {
        add_word(name, value);
    }

    print_words();

    return 0;
}