//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

struct word {
    char *english;
    char *cat;
};

int main() {
    FILE *dictionary;
    struct word words[MAX_WORDS];
    int num_words = 0;
    char line[MAX_WORD_LENGTH];
    char *token;

    // Load dictionary
    dictionary = fopen("dictionary.txt", "r");
    if (dictionary == NULL) {
        printf("Error loading dictionary.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, dictionary)!= NULL) {
        token = strtok(line, " ");
        if (token == NULL)
            continue;

        if (num_words >= MAX_WORDS) {
            printf("Dictionary too large.\n");
            fclose(dictionary);
            return 2;
        }

        words[num_words].english = strdup(token);
        words[num_words].cat = strdup("");
        num_words++;
    }

    fclose(dictionary);

    // Translate
    char input[MAX_WORD_LENGTH];
    printf("Enter text to translate:\n");
    fgets(input, MAX_WORD_LENGTH, stdin);

    token = strtok(input, " ");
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

        token = strtok(NULL, " ");
    }

    printf("\n");

    return 0;
}