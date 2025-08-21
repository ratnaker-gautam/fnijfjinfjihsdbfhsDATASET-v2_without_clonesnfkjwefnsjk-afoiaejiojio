//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

void read_file(FILE* file, struct Word* words) {
    char line[1024];
    char* word_start = NULL;
    int word_length = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char* line_start = line;
        while ((word_start = strpbrk(line_start, " \t\r\n"))!= NULL) {
            if (word_length >= MAX_WORD_LENGTH) {
                printf("Error: Word is too long.\n");
                exit(1);
            }

            strncpy(words->word, line_start, word_length);
            words->word[word_length] = '\0';
            words->count++;

            word_length = 0;
            line_start = word_start + 1;
        }

        if (word_length > 0) {
            strncpy(words->word, line_start, word_length);
            words->word[word_length] = '\0';
            words->count++;
        }
    }
}

void print_words(struct Word* words) {
    int i;

    for (i = 0; i < 10; i++) {
        if (words[i].count == 0) {
            break;
        }

        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    struct Word words[10];
    memset(words, 0, sizeof(words));

    read_file(file, words);
    fclose(file);

    print_words(words);

    return 0;
}