//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *word;
    WordFrequency *word_frequency;
    int num_words = 0;
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    word_frequency = (WordFrequency *) malloc(MAX_WORDS * sizeof(WordFrequency));

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, " \n\r\t.?!:;\"'");
        while (word!= NULL) {
            if (strlen(word) <= MAX_WORD_LENGTH) {
                for (i = 0; i < num_words; i++) {
                    if (strcmp(word_frequency[i].word, word) == 0) {
                        word_frequency[i].count++;
                        break;
                    }
                }
                if (i == num_words) {
                    strcpy(word_frequency[num_words].word, word);
                    word_frequency[num_words].count = 1;
                    num_words++;
                }
            }
            word = strtok(NULL, " \n\r\t.?!:;\"'");
        }
    }

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequency[i].word, word_frequency[i].count);
    }

    free(word_frequency);
    fclose(file);

    return 0;
}