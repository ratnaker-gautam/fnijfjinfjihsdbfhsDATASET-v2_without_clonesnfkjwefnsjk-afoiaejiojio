//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

struct word {
    char *english;
    char *cat;
};

int main() {
    struct word words[MAX_WORDS];
    int num_words = 0;
    char line[1024];
    char *token;

    // Load dictionary
    FILE *dict = fopen("dictionary.txt", "r");
    if (dict == NULL) {
        printf("Error: could not open dictionary file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), dict)!= NULL) {
        token = strtok(line, " \t\n");
        if (token == NULL)
            continue;

        while (num_words >= MAX_WORDS) {
            printf("Error: dictionary too large.\n");
            return 1;
        }

        words[num_words].english = strdup(token);
        words[num_words].cat = strdup(strtok(NULL, " \t\n"));
        num_words++;
    }

    fclose(dict);

    // Translate input
    printf("Enter text to translate:\n");
    fgets(line, sizeof(line), stdin);

    token = strtok(line, " \t\n");
    while (token!= NULL) {
        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(token, words[i].english) == 0) {
                printf("%s ", words[i].cat);
                break;
            }
        }

        if (i == num_words) {
            printf("%s ", token);
        }

        token = strtok(NULL, " \t\n");
    }

    printf("\n");

    return 0;
}