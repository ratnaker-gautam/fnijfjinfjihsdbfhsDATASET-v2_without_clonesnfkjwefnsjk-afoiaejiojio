//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Dennis Ritchie
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 30

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *file;
    char line[1000];
    char *word;
    int i;
    bool found = false;
    WordFrequency words[MAX_WORDS];

    for (i = 0; i < MAX_WORDS; i++) {
        words[i].word[0] = '\0';
        words[i].count = 0;
    }

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, " ");

        while (word!= NULL) {
            if (strlen(word) < MAX_WORD_LENGTH) {
                int j;
                for (j = 0; j < strlen(word); j++) {
                    if (!isalpha(word[j])) {
                        word[j] = '\0';
                        break;
                    }
                }

                found = false;

                for (j = 0; j < i; j++) {
                    if (strcmp(word, words[j].word) == 0) {
                        words[j].count++;
                        found = true;
                        break;
                    }
                }

                if (!found) {
                    strcpy(words[i].word, word);
                    words[i].count++;
                    i++;
                }
            }

            word = strtok(NULL, " ");
        }
    }

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].word[0]!= '\0') {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    fclose(file);

    return 0;
}