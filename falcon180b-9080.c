//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} Word;

void init_words(Word *words) {
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].frequency = 0;
        strcpy(words[i].word, "");
    }
}

void add_word(Word *words, char *word) {
    int index = 0;
    while (index < MAX_WORDS && strcmp(words[index].word, word)!= 0) {
        index++;
    }
    if (index == MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        return;
    }
    words[index].frequency++;
}

void print_words(Word *words) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].frequency > 0) {
            printf("%s: %d\n", words[i].word, words[i].frequency);
        }
    }
}

void generate_sentence(char *sentence, Word *words, int num_words) {
    strcpy(sentence, "");
    for (int i = 0; i < num_words; i++) {
        int index = rand() % MAX_WORDS;
        while (strcmp(words[index].word, "") == 0) {
            index = (index + 1) % MAX_WORDS;
        }
        strcat(sentence, words[index].word);
        strcat(sentence, " ");
    }
    strcat(sentence, ".");
}

int main() {
    Word words[MAX_WORDS];
    init_words(words);

    char input[MAX_WORD_LENGTH];
    while (true) {
        printf("Enter a word: ");
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';
        add_word(words, input);
    }

    return 0;
}