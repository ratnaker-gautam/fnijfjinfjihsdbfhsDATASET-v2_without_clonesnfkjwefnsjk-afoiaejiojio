//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 10

typedef struct {
    char word[MAX_WORD_LEN];
    int len;
} Word;

typedef struct {
    int count;
    Word words[MAX_WORDS];
} Sentence;

void init_sentence(Sentence *sentence) {
    sentence->count = 0;
}

void add_word(Sentence *sentence, char *word) {
    Word w;
    strcpy(w.word, word);
    w.len = strlen(word);
    if (sentence->count >= MAX_WORDS) {
        printf("Error: sentence too long\n");
        exit(1);
    }
    sentence->words[sentence->count++] = w;
}

void print_sentence(Sentence *sentence) {
    for (int i = 0; i < sentence->count; i++) {
        printf("%s ", sentence->words[i].word);
    }
    printf("\n");
}

int main() {
    char input[1000];
    Sentence sentence;
    init_sentence(&sentence);

    printf("Enter a sentence:\n");
    fgets(input, sizeof(input), stdin);
    char *word = strtok(input, " ");

    while (word!= NULL) {
        add_word(&sentence, word);
        word = strtok(NULL, " ");
    }

    print_sentence(&sentence);

    return 0;
}