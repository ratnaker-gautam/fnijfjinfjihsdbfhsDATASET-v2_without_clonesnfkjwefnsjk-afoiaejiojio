//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000
#define MAX_WORD_COUNT 100

typedef struct word_count_t {
    char word[MAX_LENGTH];
    int count;
} word_count_t;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LENGTH];
    word_count_t word_counts[MAX_WORD_COUNT];
    int word_count_index = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LENGTH, file)!= NULL) {
        char *word = strtok(line, " \t\n\r\f\v,.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < word_count_index; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == word_count_index) {
                if (word_count_index >= MAX_WORD_COUNT) {
                    printf("Maximum word count reached.\n");
                    break;
                }
                strcpy(word_counts[word_count_index].word, word);
                word_counts[word_count_index].count = 1;
                word_count_index++;
            }
            word = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }

    fclose(file);

    printf("Word counts:\n");
    for (int i = 0; i < word_count_index; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}