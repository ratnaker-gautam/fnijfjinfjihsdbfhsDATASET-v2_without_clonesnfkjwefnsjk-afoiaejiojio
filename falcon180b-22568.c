//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 100
#define WORD_LENGTH 10

struct word {
    char word[WORD_LENGTH];
    int length;
};

struct word words[MAX_WORDS];

void init_words() {
    int i, j;
    char word[WORD_LENGTH];

    for (i = 0; i < MAX_WORDS; i++) {
        words[i].length = rand() % (WORD_LENGTH - 3) + 3;
        for (j = 0; j < words[i].length; j++) {
            word[j] = rand() % 26 + 'a';
            words[i].word[j] = tolower(word[j]);
        }
        words[i].word[words[i].length] = '\0';
    }
}

int main() {
    int i, j, correct = 0, wrong = 0;
    int start_time, end_time;
    int elapsed_time;
    char input[WORD_LENGTH];
    int word_index;

    srand(time(NULL));
    init_words();

    printf("C Typing Speed Test\n");
    printf("---------------------\n");

    start_time = clock();

    for (i = 0; i < 10; i++) {
        word_index = rand() % MAX_WORDS;
        printf("Word %d: ", i + 1);
        for (j = 0; j < words[word_index].length; j++) {
            printf("%c", words[word_index].word[j]);
        }
        printf("\n");

        fgets(input, WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, words[word_index].word) == 0) {
            correct++;
        } else {
            wrong++;
        }
    }

    end_time = clock();
    elapsed_time = (end_time - start_time) / (double) CLOCKS_PER_SEC;

    printf("\nTest Results:\n");
    printf("---------------------\n");
    printf("Correct words: %d\n", correct);
    printf("Wrong words: %d\n", wrong);
    printf("Elapsed time: %.2f seconds\n", elapsed_time);
    printf("Words per minute: %.2f\n", (double) correct / (elapsed_time / 60));

    return 0;
}