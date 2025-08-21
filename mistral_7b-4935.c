//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define NUM_FORBIDDEN_WORDS 5
#define WORD_SIZE 64

// Function to check if a given word is in the forbidden words list
int is_forbidden_word(const char *word) {
    int i;
    char forbidden_words[NUM_FORBIDDEN_WORDS][WORD_SIZE];
    FILE *fp = fopen("forbidden_words.txt", "r");

    if (fp == NULL) {
        perror("Error opening forbidden_words.txt");
        return 1;
    }

    for (i = 0; i < NUM_FORBIDDEN_WORDS && fgets(forbidden_words[i], WORD_SIZE, fp) != NULL; ++i) {
        size_t len = strlen(forbidden_words[i]);
        if (len > 0 && strcmp(forbidden_words[i], word) == 0) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int main(int argc, char *argv[]) {
    FILE *input_file = NULL, *output_file = NULL;
    char line[MAX_LINE_LENGTH];
    char *word = NULL;
    size_t capacity = 0, size = 0;
    int forbidden = 0;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    input_file = fopen(argv[1], "r");
    output_file = fopen(argv[2], "w");

    if (input_file == NULL || output_file == NULL) {
        perror("Error opening files");
        exit(EXIT_FAILURE);
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)) {
        word = strtok(line, " \t\r\n");

        while (word != NULL) {
            for (size_t i = 0; i < strlen(word); ++i) {
                word[i] = tolower(word[i]);
            }

            if (!is_forbidden_word(word)) {
                fprintf(output_file, "%s ", word);
                forbidden = 0;
            } else {
                if (!forbidden) {
                    fprintf(output_file, "FORBIDDEN_WORD ");
                    forbidden = 1;
                }
            }

            size += strlen(word) + 1;
            capacity += strlen(line) + 1;

            word = strtok(NULL, " \t\r\n");
        }
    }

    realloc(&word, size);
    fclose(input_file);
    fclose(output_file);

    printf("Filtered output:\n%s\n", word);
    free(word);

    return EXIT_SUCCESS;
}