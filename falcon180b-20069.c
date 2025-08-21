//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define MIN_WORD_LENGTH 3

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    srand(time(NULL));

    file = fopen("sample_text.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            if (strlen(word) >= MIN_WORD_LENGTH) {
                for (i = 0; i < numWords; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].frequency++;
                        break;
                    }
                }

                if (i == numWords) {
                    strcpy(words[numWords].word, word);
                    words[numWords].frequency = 1;
                    numWords++;
                }
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Word\tFrequency\n");

    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    return 0;
}