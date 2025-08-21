//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int count;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

int is_separator(char c) {
    return (isspace((unsigned char)c) || c == '\n');
}

void add_word(char *word) {
    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }

    strcpy(words[num_words].word, word);
    words[num_words].count = 1;
    num_words++;
}

void process_line(char *line) {
    int start = 0;
    int current_word_index = 0;

    for (int i = 0; line[i] != '\0'; i++) {
        if (is_separator(line[i])) {
            if (start) {
                add_word(&line[start]);
                start = 0;
            }
        } else {
            if (!start) {
                start = i;
            }
        }
    }

    if (start) {
        add_word(&line[start]);
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    char buffer[1024];

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        process_line(buffer);
    }

    fclose(file);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}