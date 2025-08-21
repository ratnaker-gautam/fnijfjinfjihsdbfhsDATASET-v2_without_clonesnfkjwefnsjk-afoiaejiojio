//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency freq[MAX_WORDS];
    int numWords = 0;

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int i = 0;
        while (isspace(line[i])) {
            i++;
        }
        if (line[i]!= '\0') {
            while (!isspace(line[i])) {
                strncat(word, &line[i], 1);
                i++;
            }
            strncat(word, "\0", 1);
            bool found = false;
            for (int j = 0; j < numWords; j++) {
                if (strcmp(word, freq[j].word) == 0) {
                    freq[j].count++;
                    found = true;
                    break;
                }
            }
            if (!found) {
                strcpy(freq[numWords].word, word);
                freq[numWords].count = 1;
                numWords++;
            }
        }
    }

    fclose(file);

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", freq[i].word, freq[i].count);
    }

    return 0;
}