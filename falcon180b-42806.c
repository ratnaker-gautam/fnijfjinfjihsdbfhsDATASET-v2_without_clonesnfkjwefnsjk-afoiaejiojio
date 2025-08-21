//Falcon-180B DATASET v1.0 Category: Error handling ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024
#define MAX_WORD 64
#define MAX_NAME 64

typedef struct {
    char *name;
    int count;
} WordCount;

int compare_strings(const char *s1, const char *s2) {
    return strcasecmp(s1, s2);
}

void print_word_counts(WordCount *counts, int count) {
    qsort(counts, count, sizeof(WordCount), compare_strings);
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", counts[i].name, counts[i].count);
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        exit(1);
    }

    char line[MAX_LINE];
    WordCount counts[MAX_WORD];
    int count = 0;

    while (fgets(line, MAX_LINE, file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < count; i++) {
                if (strcmp(word, counts[i].name) == 0) {
                    counts[i].count++;
                    break;
                }
            }
            if (i == count) {
                if (count >= MAX_WORD) {
                    printf("Error: too many unique words\n");
                    exit(1);
                }
                counts[count].name = strdup(word);
                counts[count].count = 1;
                count++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
    print_word_counts(counts, count);

    for (int i = 0; i < count; i++) {
        free(counts[i].name);
    }

    return 0;
}