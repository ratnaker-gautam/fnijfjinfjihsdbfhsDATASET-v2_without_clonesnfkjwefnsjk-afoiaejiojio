//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_THEORIES 100
#define MAX_THEORY_LENGTH 100
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 10

typedef struct {
    char theory[MAX_THEORY_LENGTH];
    int length;
} Theory;

Theory theories[MAX_THEORIES];
int num_theories = 0;

void generate_theory(int length) {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int num_words = 0;
    int i, j;

    srand(time(NULL));
    for (i = 0; i < length; i++) {
        char word[MAX_WORD_LENGTH];
        int word_length = rand() % MAX_WORD_LENGTH + 1;
        for (j = 0; j < word_length; j++) {
            char c = toupper(rand() % 26 + 'A');
            word[j] = c;
        }
        word[j] = '\0';
        strcpy(words[num_words], word);
        num_words++;
    }

    strcpy(theories[num_theories].theory, words[0]);
    theories[num_theories].length = length;
    num_theories++;

    for (i = 1; i < num_words; i++) {
        int index = rand() % num_theories;
        strcat(theories[index].theory, " ");
        strcat(theories[index].theory, words[i]);
        theories[index].length++;
    }
}

void print_theory(int index) {
    printf("%s\n", theories[index].theory);
}

int main() {
    int i, length;

    srand(time(NULL));
    for (i = 0; i < MAX_THEORIES; i++) {
        length = rand() % MAX_THEORY_LENGTH + 1;
        generate_theory(length);
    }

    printf("Enter the index of the theory you want to print:\n");
    scanf("%d", &i);
    print_theory(i);

    return 0;
}