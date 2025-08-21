//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    WordCount word_counts[MAX_WORD_COUNT] = {{0}};

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int i;
            for (i = 0; i < MAX_WORD_COUNT; i++) {
                if (strcmp(token, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == MAX_WORD_COUNT) {
                strncpy(word_counts[0].word, token, MAX_WORD_LENGTH - 1);
                word_counts[0].word[MAX_WORD_LENGTH - 1] = '\0';
                word_counts[0].count = 1;
                for (i = 1; i < MAX_WORD_COUNT; i++) {
                    memcpy(&word_counts[i], &word_counts[i - 1], sizeof(WordCount));
                }
            }
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printf("Word counts:\n");
    for (int i = 0; i < MAX_WORD_COUNT; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }

    return 0;
}