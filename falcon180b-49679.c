//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32

typedef struct {
    char *word;
    int count;
} WordCount;

void process_line(char *line, WordCount *word_counts) {
    char *word = strtok(line, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
            }
        }
        WordCount *count = NULL;
        if (strcmp(word, "the") == 0) {
            count = &word_counts[0];
        } else if (strcmp(word, "and") == 0) {
            count = &word_counts[1];
        } else if (strcmp(word, "of") == 0) {
            count = &word_counts[2];
        } else {
            count = &word_counts[3];
        }
        count->count++;
        word = strtok(NULL, ",.?!;:");
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    WordCount word_counts[4] = {{.word = "the",.count = 0},
                                 {.word = "and",.count = 0},
                                 {.word = "of",.count = 0},
                                 {.word = "to",.count = 0}};

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        process_line(line, word_counts);
    }

    fclose(file);

    printf("Word counts:\n");
    printf("The: %d\n", word_counts[0].count);
    printf("And: %d\n", word_counts[1].count);
    printf("Of: %d\n", word_counts[2].count);
    printf("To: %d\n", word_counts[3].count);

    return 0;
}