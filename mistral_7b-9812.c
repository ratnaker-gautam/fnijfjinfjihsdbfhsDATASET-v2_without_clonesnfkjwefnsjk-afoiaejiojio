//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    Word words[MAX_WORDS];
    int num_words = 0;
    char line[1024];

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " ,.\t\n\r\f\v");
        while (token != NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcasecmp(words[i].word, token) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                if (num_words < MAX_WORDS) {
                    strcpy(words[num_words].word, token);
                    words[num_words].count = 1;
                    num_words++;
                } else {
                    printf("Warning: Reached maximum number of words.\n");
                    break;
                }
            }
            token = strtok(NULL, " ,.\t\n\r\f\v");
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}