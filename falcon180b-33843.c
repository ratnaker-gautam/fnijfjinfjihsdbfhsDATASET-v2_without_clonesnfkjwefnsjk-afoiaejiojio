//Falcon-180B DATASET v1.0 Category: Text processing ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

char *words[MAX_WORDS];
int num_words = 0;

void read_file(FILE *file) {
    char ch;
    int in_word = 0;
    char word[MAX_WORD_LEN];

    while ((ch = fgetc(file))!= EOF) {
        if (isspace(ch)) {
            if (in_word) {
                words[num_words++] = strdup(word);
                in_word = 0;
            }
        } else {
            in_word = 1;
            strncat(word, &ch, 1);
        }
    }

    if (in_word) {
        words[num_words++] = strdup(word);
    }
}

void process_words() {
    for (int i = 0; i < num_words; i++) {
        printf("%s\n", words[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        exit(1);
    }

    read_file(file);
    fclose(file);

    process_words();

    for (int i = 0; i < num_words; i++) {
        free(words[i]);
    }

    return 0;
}