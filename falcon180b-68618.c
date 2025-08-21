//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} word_t;

word_t words[MAX_WORDS];
int num_words = 0;

void add_word(char* w) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, w) == 0) {
            words[i].count++;
            return;
        }
    }
    if (num_words == MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(words[num_words].word, w);
    words[num_words].count = 1;
    num_words++;
}

void print_words() {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char** argv) {
    char line[MAX_WORD_LEN + 1];
    char* token;
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            add_word(token);
            token = strtok(NULL, ",.?!;:");
        }
    }
    print_words();
    return 0;
}