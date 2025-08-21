//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int count;
    char word[50];
} word_t;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    word_t words[256];
    int num_words = 0;
    char current_word[50];

    while (fscanf(file, "%s%*[^\n]", current_word) != EOF) {
        int found = 0;
        for (int i = 0; i < num_words; ++i) {
            if (strcmp(current_word, words[i].word) == 0) {
                words[i].count++;
                found = 1;
                break;
            }
        }

        if (!found) {
            strcpy(words[num_words].word, current_word);
            words[num_words].count = 1;
            ++num_words;
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (int i = 0; i < num_words; ++i) {
        for (int j = 0; j < words[i].count; ++j) {
            printf("%s ", words[i].word);
        }
        printf("%d\n", words[i].count);
    }

    return 0;
}