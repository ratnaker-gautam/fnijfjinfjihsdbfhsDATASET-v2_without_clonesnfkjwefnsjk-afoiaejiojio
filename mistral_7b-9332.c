//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_WORDS 1000
#define MAX_LENGTH 50
#define NUM_ROUNDS 10

typedef struct {
    char word[MAX_LENGTH + 1];
    int length;
} Word;

void print_instruction() {
    printf("\n-----------------------------------------\n");
    printf("|          Typing Speed Test             |\n");
    printf("|---------------------------------------|\n");
    printf("| Type the following words as fast as you can|\n");
    printf("| in the next %d rounds                  |\n", NUM_ROUNDS);
    printf("-----------------------------------------\n");
}

void print_words(Word words[]) {
    for (int i = 0; i < NUM_ROUNDS; i++) {
        printf("\nRound %d:\n", i + 1);
        printf("Type the following word: %s\n", words[i].word);
    }
}

void read_input(Word words[], char input[]) {
    for (int i = 0; i < NUM_ROUNDS; i++) {
        scanf("%s", input);
        if (strlen(input) != words[i].length) {
            printf("Error! Wrong length for word %s. Please try again.\n", words[i].word);
            i--;
            continue;
        }
        strcpy(words[i].word, input);
    }
}

void print_results(Word words[]) {
    long long total_time = 0;
    for (int i = 0; i < NUM_ROUNDS; i++) {
        printf("\nWord: %s", words[i].word);
        clock_t start = clock();
        scanf("%s", words[i].word);
        clock_t end = clock();
        total_time += (end - start);
        printf("Time taken: %lfs\n", (double)(end - start) / CLOCKS_PER_SEC);
    }

    printf("\n-----------------------------------------\n");
    printf("|           Typing Results              |\n");
    printf("|---------------------------------------|\n");
    printf("| Your average typing speed is %lld wpm |\n", (long long)(NUM_ROUNDS * (double)(MAX_LENGTH) / (total_time / CLOCKS_PER_SEC / NUM_ROUNDS)));
    printf("-----------------------------------------\n");
}

int main() {
    srand(time(NULL));
    Word words[MAX_WORDS];

    print_instruction();

    for (int i = 0; i < NUM_ROUNDS; i++) {
        int length = rand() % MAX_LENGTH + 1;
        char word[MAX_LENGTH + 1];

        for (int j = 0; j < length; j++) {
            word[j] = 'a' + (rand() % 26);
        }
        word[length] = '\0';

        strcpy(words[i].word, word);
        words[i].length = length;
    }

    print_words(words);
    read_input(words, "");
    print_results(words);

    return 0;
}