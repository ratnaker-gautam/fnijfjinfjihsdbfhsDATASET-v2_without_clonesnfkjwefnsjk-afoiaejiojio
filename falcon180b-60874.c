//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORD_LENGTH 10
#define MAX_TIME 60

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void generate_word(Word *word) {
    int i;
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        word->word[i] = 'a' + rand() % 26;
    }
    word->length = rand() % MAX_WORD_LENGTH + 1;
}

int main() {
    int score = 0;
    int correct_words = 0;
    int total_words = 0;
    int time_left = MAX_TIME;
    char input[MAX_WORD_LENGTH];
    Word word;

    srand(time(NULL));

    printf("Welcome to the Typing Speed Test!\n");
    printf("You have %d seconds to type as many words as possible.\n", MAX_TIME);
    printf("Press enter to begin...\n");
    getchar();

    while (time_left > 0) {
        generate_word(&word);
        printf("%s ", word.word);
        fflush(stdout);

        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(word.word, input) == 0) {
            correct_words++;
        }

        total_words++;
        time_left--;

        if (time_left == 0) {
            break;
        }
    }

    score = (int) (correct_words / (double) total_words * MAX_TIME);

    printf("\nTest complete! Your score is %d out of %d.\n", score, MAX_TIME);

    return 0;
}