//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

struct word {
    char *english;
    char *cat;
};

int main() {
    struct word words[MAX_WORDS];
    int num_words = 0;

    // Load words from file
    FILE *fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error loading words.txt\n");
        exit(1);
    }

    char line[100];
    while (fgets(line, sizeof(line), fp)) {
        char *english = strtok(line, " ");
        char *cat = strtok(NULL, " ");

        if (english == NULL || cat == NULL) {
            printf("Invalid line in words.txt: %s\n", line);
            continue;
        }

        words[num_words].english = strdup(english);
        words[num_words].cat = strdup(cat);
        num_words++;
    }

    fclose(fp);

    // Main loop
    char input[MAX_WORD_LENGTH];
    while (1) {
        printf("Enter a phrase to translate: ");
        fgets(input, sizeof(input), stdin);

        int len = strlen(input);
        if (len == 0 || input[len - 1]!= '\n') {
            printf("Invalid input\n");
            continue;
        }

        // Translate words
        input[len - 1] = '\0';
        char *token = strtok(input, " ");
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
    }

    return 0;
}