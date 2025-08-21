//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_count_t;

word_count_t words[MAX_WORDS];
int num_words = 0;

void add_word(char* str) {
    int len = strlen(str);
    if (len > MAX_WORD_LENGTH) {
        len = MAX_WORD_LENGTH;
    }
    strncpy(words[num_words].word, str, len);
    words[num_words].count = 1;
    num_words++;
}

void count_words(char* str) {
    char* word = strtok(str, ",.?!;:");
    while (word!= NULL) {
        add_word(word);
        word = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts() {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        count_words(line);
    }

    fclose(file);
    print_word_counts();

    return 0;
}