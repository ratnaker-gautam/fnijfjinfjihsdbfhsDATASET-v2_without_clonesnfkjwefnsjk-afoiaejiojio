//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

int main() {
    char *word = "The quick brown fox jumps over the lazy dog. ";
    int word_length = strlen(word);
    int difficulty = 1;
    int score = 0;
    int correct = 0;

    srand(time(NULL));
    int random_index = rand() % word_length;
    char *random_word = malloc(word_length + 1);
    strncpy(random_word, word + random_index, word_length - random_index);
    random_word[word_length - random_index] = '\0';

    printf("Welcome to the C Typing Speed Test!\n");
    printf("You will be typing the following phrase:\n%s\n", random_word);
    printf("Press any key to begin...\n");
    getchar();

    clock_t start_time = clock();
    int time_elapsed = 0;

    while (time_elapsed < 60) {
        char input[100];
        fgets(input, sizeof(input), stdin);
        int input_length = strlen(input);

        for (int i = 0; i < input_length; i++) {
            if (tolower(input[i]) == tolower(random_word[i])) {
                correct++;
            } else {
                score -= difficulty;
            }
        }

        if (input_length >= word_length) {
            printf("Congratulations! You have finished typing the phrase.\n");
            printf("Your final score is %d out of %d.\n", score, word_length);
            break;
        }

        time_elapsed = (clock() - start_time) / (double) CLOCKS_PER_SEC;
        printf("Time elapsed: %d seconds\n", (int) time_elapsed);
        printf("Score: %d\n", score);
        printf("Correct characters: %d\n", correct);
        printf("Difficulty: %d\n", difficulty);
        printf("Press any key to continue...\n");
        getchar();

        if (time_elapsed >= 60) {
            printf("Time's up! Your final score is %d out of %d.\n", score, word_length);
            break;
        }
    }

    free(random_word);
    return 0;
}