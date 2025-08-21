//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct {
    char *name;
    char *value;
} Word;

int main() {
    FILE *file;
    char line[1024];
    char delimiter[] = " \t\r\n\a";
    Word words[MAX_WORDS];
    int num_words = 0;

    file = fopen("resume.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, delimiter);

        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }

            Word *curr_word = &words[num_words];
            curr_word->name = malloc(strlen(token) + 1);
            curr_word->value = malloc(strlen(token) + 1);

            strcpy(curr_word->name, token);
            strcpy(curr_word->value, token);

            num_words++;

            token = strtok(NULL, delimiter);
        }
    }

    fclose(file);

    // Print out the parsed resume
    for (int i = 0; i < num_words; i++) {
        printf("%s: %s\n", words[i].name, words[i].value);
    }

    for (int i = 0; i < num_words; i++) {
        free(words[i].name);
        free(words[i].value);
    }

    return 0;
}