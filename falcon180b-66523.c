//Falcon-180B DATASET v1.0 Category: Educational ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WORDS 100

typedef struct {
    char word[MAX_WORDS][20];
    int count[MAX_WORDS];
} WordCount;

void initialize_counts(WordCount *counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        counts->count[i] = 0;
        strcpy(counts->word[i], "");
    }
}

void print_counts(WordCount *counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (counts->count[i] > 0) {
            printf("%s: %d\n", counts->word[i], counts->count[i]);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    WordCount counts;
    initialize_counts(&counts);

    char word[20];
    while (fscanf(file, "%s", word)!= EOF) {
        for (int i = 0; i < MAX_WORDS; i++) {
            if (strcmp(word, counts.word[i]) == 0) {
                counts.count[i]++;
                break;
            }
            else if (counts.count[i] == 0) {
                strcpy(counts.word[i], word);
                counts.count[i]++;
                break;
            }
        }
    }

    fclose(file);

    print_counts(&counts);

    return 0;
}