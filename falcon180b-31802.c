//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void generate_words(Word words[]) {
    srand(time(NULL));

    for (int i = 0; i < MAX_WORDS; i++) {
        int length = rand() % 10 + 1;
        char word[MAX_WORD_LENGTH];

        for (int j = 0; j < length; j++) {
            word[j] = 'a' + rand() % 26;
        }

        strcpy(words[i].word, word);
        words[i].length = length;
    }
}

int main() {
    Word words[MAX_WORDS];
    int max_correct = 0;
    int current_correct = 0;
    int total_words = 0;

    generate_words(words);

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will have 60 seconds to type as many words as possible.\n");
    printf("Press enter to begin...\n");

    fflush(stdin);
    scanf("%*s");

    clock_t start = clock();

    while (clock() - start < CLOCKS_PER_SEC * 60) {
        Word current_word = words[total_words % MAX_WORDS];
        printf("%s\n", current_word.word);

        char input[MAX_WORD_LENGTH];
        fgets(input, MAX_WORD_LENGTH, stdin);

        if (strcmp(input, current_word.word) == 0) {
            current_correct++;
        }

        total_words++;
    }

    clock_t end = clock();

    double time_taken = ((double) (end - start)) / CLOCKS_PER_SEC;
    int words_per_minute = total_words / (time_taken * 60);

    printf("\nTime taken: %.2f seconds\n", time_taken);
    printf("Words per minute: %d\n", words_per_minute);

    if (max_correct < current_correct) {
        max_correct = current_correct;
    }

    printf("Your best score is %d correct words in 60 seconds!\n", max_correct);

    return 0;
}