//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE *file, char *filename, WordCount words[]) {
    char line[MAX_WORD_LENGTH];
    char *word;

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, " \t\n\r\f\v.,!?;:\"'");
        while (word!= NULL) {
            if (strlen(word) > 0) {
                int i;
                for (i = 0; i < MAX_WORDS; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (i == MAX_WORDS) {
                    strcpy(words[i].word, word);
                    words[i].count = 1;
                }
            }
            word = strtok(NULL, " \t\n\r\f\v.,!?;:\"'");
        }
    }
}

void print_word_counts(WordCount words[]) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(words[i].word, "")!= 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    WordCount words[MAX_WORDS];

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    read_file(file, argv[1], words);
    print_word_counts(words);

    fclose(file);

    return 0;
}