//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void read_file(char *filename, Word *word_array) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = getline(&line, &len, file))!= -1) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                    break;
                }
            }
            if (strlen(word) > 0) {
                int index = 0;
                while (index < MAX_WORDS && word_array[index].count > 0) {
                    index++;
                }
                if (index < MAX_WORDS) {
                    strcpy(word_array[index].word, word);
                    word_array[index].count = 1;
                } else {
                    printf("Warning: maximum number of words (%d) exceeded\n", MAX_WORDS);
                }
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
}

void print_word_counts(Word *word_array) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_array[i].count > 0) {
            printf("%s: %d\n", word_array[i].word, word_array[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Word word_array[MAX_WORDS];
    read_file(argv[1], word_array);
    print_word_counts(word_array);

    return 0;
}