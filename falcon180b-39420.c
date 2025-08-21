//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WORD_COUNT 10
#define WORD_LENGTH 5

int main() {
    char words[WORD_COUNT][WORD_LENGTH] = {
        {"type"}, {"test"}, {"speed"}, {"program"}, {"example"},
        {"unique"}, {"shape"}, {"shifting"}, {"style"}, {"instruction"}
    };
    int word_index = 0;
    int letter_index = 0;
    int correct_count = 0;
    int wrong_count = 0;
    int total_count = 0;
    int score = 0;
    int speed = 0;
    int i;
    int j;
    int k;
    time_t start_time;
    time_t end_time;
    double elapsed_time;
    char input_word[WORD_LENGTH + 1];

    for (i = 0; i < WORD_COUNT; i++) {
        printf("Word %d: ", i + 1);
        for (j = 0; j < WORD_LENGTH; j++) {
            printf("_");
        }
        printf("\n");
    }

    srand(time(NULL));
    word_index = rand() % WORD_COUNT;
    letter_index = rand() % WORD_LENGTH;

    start_time = time(NULL);
    while (1) {
        if (letter_index == WORD_LENGTH) {
            letter_index = 0;
            word_index = (word_index + 1) % WORD_COUNT;
        }
        if (word_index == WORD_COUNT - 1) {
            break;
        }
        input_word[0] = words[word_index][letter_index];
        input_word[1] = '\0';
        printf("Type the word: %s\n", input_word);
        scanf("%s", input_word);

        if (strcmp(input_word, words[word_index]) == 0) {
            correct_count++;
        } else {
            wrong_count++;
        }
        total_count++;

        letter_index++;
    }

    end_time = time(NULL);
    elapsed_time = difftime(end_time, start_time);

    speed = (int) (total_count / (elapsed_time * 60));

    printf("Correct count: %d\n", correct_count);
    printf("Wrong count: %d\n", wrong_count);
    printf("Total count: %d\n", total_count);
    printf("Score: %d\n", score);
    printf("Speed: %d words per minute\n", speed);

    return 0;
}