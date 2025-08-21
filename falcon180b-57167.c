//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char *word;
    int count;
} WordCount;

void print_word_counts(WordCount *word_counts) {
    for (int i = 0; i < 26; i++) {
        if (word_counts[i].count > 0) {
            printf("%c: %d\n", 'a' + i, word_counts[i].count);
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    WordCount word_counts[26] = {0};
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int len = strlen(word);
            if (len > MAX_WORD_LENGTH) {
                len = MAX_WORD_LENGTH;
            }
            for (int i = 0; i < len; i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                    len = i;
                    break;
                }
            }
            word_counts[tolower(word[0]) - 'a'].count++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    print_word_counts(word_counts);

    fclose(file);
    return 0;
}