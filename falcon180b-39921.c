//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(const char* filename, WordCount* word_counts) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    char line[1000];
    while (fgets(line, sizeof(line), file)) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                    break;
                }
            }
            if (strlen(word) > 0) {
                int j;
                for (j = 0; j < MAX_WORDS; j++) {
                    if (strcmp(word_counts[j].word, word) == 0) {
                        word_counts[j].count++;
                        break;
                    }
                }
                if (j == MAX_WORDS) {
                    if (word_counts[MAX_WORDS - 1].word[0] == '\0') {
                        strcpy(word_counts[MAX_WORDS - 1].word, word);
                        word_counts[MAX_WORDS - 1].count = 1;
                    }
                }
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
}

void print_word_counts(WordCount* word_counts) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word[0]!= '\0') {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    WordCount word_counts[MAX_WORDS];
    memset(word_counts, 0, sizeof(word_counts));

    read_file(argv[1], word_counts);

    printf("Word counts:\n");
    print_word_counts(word_counts);

    return 0;
}