//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void read_file(const char* filename, Word* words) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    Word* current_word = words;
    char c;
    while ((c = fgetc(file))!= EOF) {
        if (isspace(c)) {
            if (current_word!= words) {
                current_word->count++;
            }
            current_word++;
        } else {
            if (current_word == words) {
                printf("Error: too many words in file\n");
                exit(1);
            }
            current_word->word[current_word->count] = c;
            current_word->count++;
        }
    }

    fclose(file);
}

void write_output(const char* filename, Word* words) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    Word* current_word = words;
    while (current_word!= words + MAX_WORDS) {
        fprintf(file, "%s: %d\n", current_word->word, current_word->count);
        current_word++;
    }

    fclose(file);
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    Word words[MAX_WORDS];
    read_file(argv[1], words);
    write_output(argv[2], words);

    return 0;
}