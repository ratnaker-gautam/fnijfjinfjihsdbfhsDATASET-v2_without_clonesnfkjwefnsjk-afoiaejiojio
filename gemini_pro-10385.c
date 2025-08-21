//GEMINI-pro DATASET v1.0 Category: Cat Language Translator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 20
#define MAX_LINE_LEN 100

typedef enum {
    CAT_NULL,
    CAT_JULIET,
    CAT_ROMEO,
} cat_t;

struct cat {
    char name[MAX_NAME_LEN];
    cat_t type;
    char speaks[MAX_LINE_LEN];
};

int main() {
    struct cat cats[] = {
        {"Juliet", CAT_JULIET, "Meow, Romeo, meow!"},
        {"Romeo", CAT_ROMEO, "Meow, Juliet, meow!"},
    };

    int num_cats = sizeof(cats) / sizeof(cats[0]);

    char input[MAX_LINE_LEN];

    while (1) {
        printf("> ");
        fgets(input, MAX_LINE_LEN, stdin);

        if (strcmp(input, "quit\n") == 0) {
            break;
        }

        int i;
        for (i = 0; i < num_cats; i++) {
            if (strstr(input, cats[i].speaks) != NULL) {
                printf("%s: %s\n", cats[i].name, input);
                break;
            }
        }

        if (i == num_cats) {
            printf("I don't understand.\n");
        }
    }

    return 0;
}