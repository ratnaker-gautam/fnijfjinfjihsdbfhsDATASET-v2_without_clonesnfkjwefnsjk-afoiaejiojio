//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BUFFER_SIZE 1024

typedef struct {
    int word_count;
    int line_count;
    int char_count;
} WordCount;

void initialize_word_count(WordCount *wc) {
    wc->word_count = 0;
    wc->line_count = 0;
    wc->char_count = 0;
}

bool is_word_boundary(char c) {
    return (c == ' ' || c == '\n' || c == '\t' || c == '\0' || c == '.' || c == ',' || c == ';' || c == '!' || c == '?');
}

void count_words(FILE *file, WordCount *wc) {
    char buffer[BUFFER_SIZE];
    bool in_word = false;
    
    while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
        wc->line_count++;
        wc->char_count += strlen(buffer);
        
        for (int i = 0; buffer[i]; i++) {
            if (is_word_boundary(buffer[i])) {
                if (in_word) {
                    wc->word_count++;
                    in_word = false;
                }
            } else {
                in_word = true;
            }
        }
        if (in_word) {
            wc->word_count++;
            in_word = false;
        }
    }
}

void display_word_count(const WordCount *wc) {
    printf("Word Count: %d\n", wc->word_count);
    printf("Line Count: %d\n", wc->line_count);
    printf("Character Count: %d\n", wc->char_count);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    WordCount wc;
    initialize_word_count(&wc);

    count_words(file, &wc);
    display_word_count(&wc);

    fclose(file);
    return EXIT_SUCCESS;
}