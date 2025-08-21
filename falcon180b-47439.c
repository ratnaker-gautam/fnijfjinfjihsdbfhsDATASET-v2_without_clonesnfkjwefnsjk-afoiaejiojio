//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_WORDS 50
#define WORD_LENGTH_MIN 5
#define WORD_LENGTH_MAX 15

void generate_word(char *word, int length) {
    int i;
    for (i = 0; i < length; i++) {
        int random_index = rand() % 26;
        word[i] = random_index + 'a';
    }
    word[length] = '\0';
}

void print_words(char *words[], int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    char words[NUM_WORDS][WORD_LENGTH_MAX];
    int num_words = 0;

    while (num_words < NUM_WORDS) {
        int word_length = rand() % (WORD_LENGTH_MAX - WORD_LENGTH_MIN + 1) + WORD_LENGTH_MIN;
        char word[word_length + 1];
        generate_word(word, word_length);

        int i;
        for (i = 0; i < num_words; i++) {
            if (strcmp(word, words[i]) == 0) {
                break;
            }
        }

        if (i == num_words) {
            strcpy(words[num_words], word);
            num_words++;
        }
    }

    int num_correct = 0;
    int num_incorrect = 0;
    int num_total = 0;

    printf("Type the following words:\n");
    print_words(words, NUM_WORDS);

    char input[WORD_LENGTH_MAX];
    while (scanf("%s", input)!= EOF) {
        int i;
        for (i = 0; i < NUM_WORDS; i++) {
            if (strcmp(input, words[i]) == 0) {
                num_correct++;
                break;
            }
        }
        if (i == NUM_WORDS) {
            num_incorrect++;
        }
        num_total++;

        printf("\n");
    }

    double accuracy = (double)num_correct / num_total * 100;
    printf("Accuracy: %.2f%%\n", accuracy);

    return 0;
}