//Falcon-180B DATASET v1.0 Category: File handling ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE *file, WordCount *word_counts, int count) {
    char line[MAX_LINE_LENGTH];
    char *word;
    int i;

    while (fgets(line, MAX_LINE_LENGTH, file)) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (strlen(word) > 0 && strlen(word) <= MAX_WORD_LENGTH) {
                for (i = 0; i < count; i++) {
                    if (strcmp(word_counts[i].word, word) == 0) {
                        word_counts[i].count++;
                        break;
                    }
                }
                if (i == count) {
                    strcpy(word_counts[count].word, word);
                    word_counts[count].count = 1;
                    count++;
                }
            }
            word = strtok(NULL, ",.?!;:");
        }
    }
}

void write_word_counts(WordCount *word_counts, int count) {
    int i;

    for (i = 0; i < count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    WordCount word_counts[MAX_WORD_COUNT];
    int count = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    read_file(file, word_counts, count);

    fclose(file);

    write_word_counts(word_counts, count);

    return 0;
}