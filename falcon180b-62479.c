//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void add_word(WordCount *word_counts, int count, char *word) {
    int i;
    for (i = 0; i < count; i++) {
        word_counts[i].word[word_counts[i].count] = '\0';
        word_counts[i].count++;
    }
    strcpy(word_counts[count].word, word);
    word_counts[count].count = 1;
}

int main() {
    FILE *input_file;
    char line[1000];
    char *word;
    int i, j, k;
    WordCount word_counts[MAX_WORDS];

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    for (i = 0; i < MAX_WORDS; i++) {
        word_counts[i].word[0] = '\0';
        word_counts[i].count = 0;
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        word = strtok(line, ",.!?;:\"'");
        while (word!= NULL) {
            for (j = 0; j < strlen(word); j++) {
                if (!isalpha(word[j])) {
                    word[j] = '\0';
                }
            }
            for (k = 0; k < i; k++) {
                if (strcmp(word_counts[k].word, word) == 0) {
                    add_word(word_counts, k, word);
                    break;
                }
            }
            if (k == i) {
                add_word(word_counts, i, word);
                i++;
            }
            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(input_file);

    for (i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }

    return 0;
}