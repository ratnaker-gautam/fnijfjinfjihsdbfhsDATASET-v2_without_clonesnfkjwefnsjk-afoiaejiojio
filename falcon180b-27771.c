//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50
#define THRESHOLD 5

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void process_file(const char* filename, Word* words) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int i = 0;
        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                char word[MAX_WORD_LENGTH];
                int j = 0;
                while (isalpha(line[i]) && j < MAX_WORD_LENGTH - 1) {
                    word[j++] = tolower(line[i++]);
                }
                word[j] = '\0';

                for (int k = 0; k < MAX_WORDS; k++) {
                    if (strcmp(words[k].word, word) == 0) {
                        words[k].count++;
                        break;
                    }
                }
            }
            i++;
        }
    }

    fclose(file);
}

int main(int argc, char* argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    Word words[MAX_WORDS];
    memset(words, 0, sizeof(words));

    process_file(argv[1], words);

    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > THRESHOLD) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}