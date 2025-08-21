//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 20

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

void read_file(FILE *file, Word words[MAX_WORDS]) {
    char line[100];
    int i = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            if (i >= MAX_WORDS) {
                break;
            }

            strcpy(words[i].word, word);
            words[i].count = 1;
            i++;

            word = strtok(NULL, ",.?!;:");
        }
    }
}

int main() {
    FILE *file;
    Word words[MAX_WORDS];

    if ((file = fopen("romeo_and_juliet.txt", "r")) == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    read_file(file, words);

    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    fclose(file);
    return 0;
}