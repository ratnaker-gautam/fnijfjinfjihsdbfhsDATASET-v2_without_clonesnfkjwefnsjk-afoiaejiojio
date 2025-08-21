//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORDS 256

typedef struct {
    char *text;
    int length;
} Word;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int numWords = 0;
    Word words[MAX_WORDS];

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }
            words[numWords].text = strdup(word);
            words[numWords].length = strlen(word);
            numWords++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Number of words: %d\n", numWords);

    for (int i = 0; i < numWords; i++) {
        printf("Word %d: %s (length %d)\n", i + 1, words[i].text, words[i].length);
    }

    for (int i = 0; i < numWords; i++) {
        free(words[i].text);
    }

    return 0;
}