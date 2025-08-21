//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define MAX_WORDS 100

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char *words[MAX_WORDS];
    int num_words = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Too many words in line\n");
                break;
            }
            words[num_words++] = word;
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    WordFrequency frequencies[MAX_WORDS];
    memset(frequencies, 0, sizeof(frequencies));

    for (int i = 0; i < num_words; i++) {
        for (int j = 0; j < num_words; j++) {
            if (i == j)
                continue;
            if (strcmp(words[i], words[j]) == 0) {
                frequencies[i].frequency++;
                break;
            }
        }
    }

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i], frequencies[i].frequency);
    }

    return 0;
}