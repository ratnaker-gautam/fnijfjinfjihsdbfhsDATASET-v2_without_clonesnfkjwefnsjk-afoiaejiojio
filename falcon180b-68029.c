//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32
#define MAX_WORD_COUNT 1024

typedef struct {
    char *word;
    int count;
} WordCount;

void count_words(char *line, WordCount *word_counts, int count) {
    char *word = strtok(line, " \t\n\r\f\v,.?!:;\"'");
    while (word!= NULL && count > 0) {
        if (strlen(word) > 0 && strlen(word) <= MAX_WORD_LENGTH) {
            int i;
            for (i = 0; i < count; i++) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == count) {
                word_counts[count].word = strdup(word);
                word_counts[count].count = 1;
                count++;
            }
        }
        word = strtok(NULL, " \t\n\r\f\v,.?!:;\"'");
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    WordCount word_counts[MAX_WORD_COUNT];
    int count = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count_words(line, word_counts, count);
    }

    fclose(file);

    printf("Word counts:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    for (int i = 0; i < count; i++) {
        free(word_counts[i].word);
    }

    return 0;
}