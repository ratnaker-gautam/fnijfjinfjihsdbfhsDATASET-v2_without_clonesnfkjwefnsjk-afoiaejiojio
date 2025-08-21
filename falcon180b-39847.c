//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    int i, j, k;
    Word words[MAX_WORDS];
    int num_words = 0;

    file = fopen("spam_data.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        i = 0;
        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                j = 0;
                while (isalpha(line[i])) {
                    line[i] = tolower(line[i]);
                    i++;
                }
                line[i] = '\0';
                for (k = 0; k < num_words; k++) {
                    if (strcmp(words[k].word, line) == 0) {
                        words[k].count++;
                        break;
                    }
                }
                if (k == num_words) {
                    strcpy(words[num_words].word, line);
                    words[num_words].count = 1;
                    num_words++;
                }
            } else {
                i++;
            }
        }
    }

    fclose(file);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}