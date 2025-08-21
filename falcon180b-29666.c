//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 10

struct word {
    char word[MAX_WORD_LENGTH];
    int length;
};

void generate_words(struct word words[]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_WORDS; i++) {
        int length = rand() % (MAX_WORD_LENGTH - 3) + 3;
        words[i].length = length;
        for (int j = 0; j < length; j++) {
            words[i].word[j] = rand() % 26 + 'a';
        }
        words[i].word[length] = '\0';
    }
}

int main() {
    struct word words[MAX_WORDS];
    generate_words(words);

    int num_words = 0;
    int num_correct = 0;
    int current_word = 0;

    printf("Welcome to the Typing Speed Test!\n");
    printf("Please type the following words as accurately and quickly as possible:\n");

    while (num_words < MAX_WORDS) {
        printf("\nWord %d: ", num_words + 1);
        for (int i = 0; i < words[current_word].length; i++) {
            printf("%c", words[current_word].word[i]);
        }
        printf("\n");

        char user_input[MAX_WORD_LENGTH];
        fgets(user_input, MAX_WORD_LENGTH, stdin);
        user_input[strcspn(user_input, "\n")] = '\0';

        if (strcmp(user_input, words[current_word].word) == 0) {
            num_correct++;
        }

        num_words++;
        current_word = (current_word + 1) % MAX_WORDS;
    }

    printf("\nYou typed %d words correctly out of %d.\n", num_correct, num_words);

    return 0;
}