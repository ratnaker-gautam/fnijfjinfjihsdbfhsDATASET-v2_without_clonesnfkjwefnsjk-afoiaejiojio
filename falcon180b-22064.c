//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int num_words = 0;
    int i, j;

    file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                for (j = 0; j < num_words; j++) {
                    if (strcmp(line + i, words[j].word) == 0) {
                        words[j].count++;
                        break;
                    }
                }
                if (j == num_words) {
                    strncpy(words[num_words].word, line + i, MAX_WORD_LENGTH - 1);
                    words[num_words].word[MAX_WORD_LENGTH - 1] = '\0';
                    words[num_words].count = 1;
                    num_words++;
                }
            }
        }
    }

    fclose(file);

    printf("Word count:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}