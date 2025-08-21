//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void initialize(WordCount* word_counts) {
    for (int i = 0; i < 26; i++) {
        word_counts[i].count = 0;
    }
}

void process_word(char* word, WordCount* word_counts) {
    if (word[0] == '\0') {
        return;
    }

    bool is_alpha = true;
    for (int i = 0; i < strlen(word); i++) {
        if (!isalpha(word[i])) {
            is_alpha = false;
            break;
        }
    }

    if (!is_alpha) {
        return;
    }

    char first_letter = tolower(word[0]);
    int index = first_letter - 'a';
    word_counts[index].count++;
}

void process_line(char* line, WordCount* word_counts) {
    char* word = strtok(line, ",.?!-");
    while (word!= NULL) {
        process_word(word, word_counts);
        word = strtok(NULL, ",.?!-");
    }
}

void print_word_counts(WordCount* word_counts) {
    for (int i = 0; i < 26; i++) {
        if (word_counts[i].count > 0) {
            printf("%c: %d\n", 'a' + i, word_counts[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LEN];
    WordCount word_counts[26];
    initialize(word_counts);

    while (fgets(line, MAX_LINE_LEN, file)!= NULL) {
        process_line(line, word_counts);
    }

    fclose(file);
    print_word_counts(word_counts);

    return 0;
}