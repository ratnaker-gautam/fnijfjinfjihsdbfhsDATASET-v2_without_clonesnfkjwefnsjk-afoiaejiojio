//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compare(const void *a, const void *b) {
    return ((*(struct word *)a).frequency - (*(struct word *)b).frequency);
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char *word;
    int i = 0;
    struct word words[MAX_WORDS];

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error: File not found.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: Maximum number of words exceeded.\n");
                fclose(file);
                return 1;
            }

            strcpy(words[i].word, word);
            words[i].frequency = 1;

            i++;

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    qsort(words, i, sizeof(struct word), compare);

    for (int j = 0; j < i; j++) {
        printf("%s: %d\n", words[j].word, words[j].frequency);
    }

    return 0;
}