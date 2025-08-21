//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    int line_number = 0;
    WordFrequency words[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        line_number++;
        char *word = strtok(line, ",.!?;:");

        while (word!= NULL) {
            int i;
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }

            int j;
            for (j = 0; j < num_words; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    words[j].frequency++;
                    break;
                }
            }

            if (j == num_words) {
                if (num_words == MAX_WORDS) {
                    printf("Error: Too many unique words.\n");
                    fclose(file);
                    return 1;
                }

                strcpy(words[num_words].word, word);
                words[num_words].frequency = 1;
                num_words++;
            }

            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    printf("Word frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}