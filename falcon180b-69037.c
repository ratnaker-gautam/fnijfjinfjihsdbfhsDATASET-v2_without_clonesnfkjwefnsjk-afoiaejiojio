//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main(int argc, char *argv[]) {
    FILE *input_file;
    char input_buffer[1024];
    char *token;
    WordFrequency word_frequencies[MAX_WORDS];
    int num_words = 0;
    int i;

    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(input_buffer, 1024, input_file)!= NULL) {
        token = strtok(input_buffer, ",.?!;:");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            strcpy(word_frequencies[num_words].word, token);
            word_frequencies[num_words].count = 1;
            num_words++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    printf("Word frequencies:\n");
    for (i = 0; i < num_words; i++) {
        if (word_frequencies[i].count > 1) {
            printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].count);
        }
    }

    return 0;
}