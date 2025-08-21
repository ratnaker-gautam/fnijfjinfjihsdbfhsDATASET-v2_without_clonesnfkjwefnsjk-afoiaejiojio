//Falcon-180B DATASET v1.0 Category: Game ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 15

struct word {
    char word[MAX_WORD_LENGTH];
    int length;
};

struct word words[MAX_WORDS];
int num_words;

void generate_word(char* word, int length) {
    int i;
    for (i = 0; i < length; i++) {
        word[i] = toupper(rand() % 26 + 'A');
    }
    word[i] = '\0';
}

void add_word(char* word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        return;
    }
    strcpy(words[num_words].word, word);
    words[num_words].length = strlen(word);
    num_words++;
}

void print_words() {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s (%d)\n", words[i].word, words[i].length);
    }
}

int main() {
    srand(time(NULL));
    num_words = 0;
    int i;
    for (i = 0; i < 10; i++) {
        char word[MAX_WORD_LENGTH];
        generate_word(word, rand() % MAX_WORD_LENGTH + 3);
        add_word(word);
    }
    print_words();
    return 0;
}