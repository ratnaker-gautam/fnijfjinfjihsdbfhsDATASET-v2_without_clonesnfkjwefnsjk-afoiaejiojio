//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: happy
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

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int i, j;

    WordCount words[MAX_WORDS];
    int numWords = 0;

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, 1000, file)!= NULL) {
        i = 0;
        while ((j = strcspn(line, ",.?!;:\"'"))!= 0) {
            strncpy(word, &line[i], j);
            word[j] = '\0';
            i += j;

            for (int k = 0; k < strlen(word); k++) {
                word[k] = tolower(word[k]);
            }

            int found = 0;
            for (int k = 0; k < numWords; k++) {
                if (strcmp(words[k].word, word) == 0) {
                    words[k].count++;
                    found = 1;
                    break;
                }
            }

            if (!found) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    fclose(file);
                    return 1;
                }

                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
        }
    }

    fclose(file);

    printf("Word Count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}