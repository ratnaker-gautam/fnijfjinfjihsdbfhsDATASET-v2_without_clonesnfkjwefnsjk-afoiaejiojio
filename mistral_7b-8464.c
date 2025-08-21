//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define BUFFER_SIZE 1024

void count_words(const char *input, char *words[]) {
    int count = 0;
    char current_word[100];
    int current_word_length = 0;

    for (int i = 0; input[i]; i++) {
        if (isspace(input[i])) {
            if (current_word_length > 0) {
                words[count++] = strndup(current_word, current_word_length);
                current_word_length = 0;
            }
        } else {
            if (current_word_length >= sizeof(current_word) - 1) {
                words = realloc(words, sizeof(char *) * (count + 2));
                words[count++] = malloc(100);
            }

            current_word[current_word_length++] = tolower(input[i]);
            current_word[current_word_length] = '\0';
        }
    }

    if (current_word_length > 0) {
        words = realloc(words, sizeof(char *) * (count + 1));
        words[count++] = strndup(current_word, current_word_length);
    }

    words[count] = NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    char buffer[BUFFER_SIZE];
    char *words[128];
    int word_count = 0;

    while (fgets(buffer, BUFFER_SIZE, file)) {
        count_words(buffer, words);
        for (int i = 0; words[i]; i++) {
            printf("%s ", words[i]);
            free(words[i]);
            word_count++;
        }
    }

    fclose(file);

    printf("\nTotal words: %d\n", word_count);

    for (int i = 0; words[i]; i++) {
        free(words[i]);
    }

    free(words);

    return 0;
}