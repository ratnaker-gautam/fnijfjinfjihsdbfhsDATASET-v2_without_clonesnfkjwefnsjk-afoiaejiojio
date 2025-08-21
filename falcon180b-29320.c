//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} Word;

int main() {
    FILE *file;
    char line[256];
    int line_count = 0;
    int total_words = 0;
    Word words[MAX_WORDS];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        line_count++;
        char *word = strtok(line, ",.!?;:\"'");
        while (word!= NULL) {
            total_words++;
            int i;
            for (i = 0; i < MAX_WORDS; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].frequency++;
                    break;
                }
            }
            if (i == MAX_WORDS) {
                strcpy(words[total_words % MAX_WORDS].word, word);
                words[total_words % MAX_WORDS].frequency = 1;
            }
            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    printf("Total words: %d\n", total_words);

    int max_frequency = 0;
    int max_index = 0;

    for (int i = 0; i < total_words % MAX_WORDS; i++) {
        if (words[i].frequency > max_frequency) {
            max_frequency = words[i].frequency;
            max_index = i;
        }
    }

    printf("The most frequent word is '%s' with a frequency of %d.\n", words[max_index].word, max_frequency);

    return 0;
}