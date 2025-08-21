//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define WORD_ARRAY_SIZE (MAX_WORD_LENGTH + 1) * 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++)
        str[i] = tolower(str[i]);
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    Word *words = malloc(WORD_ARRAY_SIZE * sizeof(Word));
    int num_words = 0;

    char line[1024], word[MAX_WORD_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        toLowerCase(line);
        char *token = strtok(line, " .,\n");
        while (token != NULL) {
            int found = 0;
            for (int i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, " .,\n");
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    free(words);
    return 0;
}