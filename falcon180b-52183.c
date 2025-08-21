//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 100
#define MAX_WORDS 100
#define MAX_LENGTH 20

typedef struct {
    char words[MAX_WORDS][MAX_LENGTH];
    int count;
} Theory;

Theory theories[MAX_THEORIES];

void generate_theory(Theory* t) {
    int i, j;
    for (i = 0; i < MAX_WORDS; i++) {
        strcpy(t->words[i], "");
    }
    t->count = 0;
    srand(time(NULL));
    for (i = 0; i < 10; i++) {
        int word_length = rand() % MAX_LENGTH + 1;
        char word[MAX_LENGTH];
        for (j = 0; j < word_length; j++) {
            word[j] = rand() % 26 + 'a';
        }
        word[word_length] = '\0';
        strcat(t->words[t->count], word);
        t->count++;
    }
}

void print_theory(Theory* t) {
    int i;
    for (i = 0; i < t->count; i++) {
        printf("%s ", t->words[i]);
    }
    printf("\n");
}

int main() {
    int i, j;
    char input[MAX_LENGTH];
    for (i = 0; i < MAX_THEORIES; i++) {
        generate_theory(&theories[i]);
    }
    while (1) {
        printf("Enter a keyword to search for: ");
        scanf("%s", input);
        for (i = 0; i < MAX_THEORIES; i++) {
            if (strstr(theories[i].words[0], input)) {
                print_theory(&theories[i]);
            }
        }
    }
    return 0;
}