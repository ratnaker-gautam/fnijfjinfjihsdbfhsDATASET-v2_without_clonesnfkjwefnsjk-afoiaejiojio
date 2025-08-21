//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int correct_answers = 0;
    int total_answers = 0;
    int score = 0;
    int time_limit = 30;
    int start_time, end_time;
    char* text = "The quick brown fox jumps over the lazy dog";
    char* user_input = malloc(sizeof(char) * 100);
    char* correct_input = malloc(sizeof(char) * 100);
    int i, j;

    srand(time(NULL));
    int rand_index = rand() % strlen(text);
    correct_input[0] = text[rand_index];
    for (i = 1; i < strlen(text); i++) {
        correct_input[i] = text[i];
    }

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will have %d seconds to type the following sentence:\n", time_limit);
    printf("%s\n", text);
    printf("Press enter to begin...\n");
    scanf("%*s");

    start_time = clock();

    while (total_answers < strlen(text)) {
        if (clock() - start_time > time_limit * CLOCKS_PER_SEC) {
            printf("Time's up! Your final score is %d.\n", score);
            break;
        }

        scanf("%s", user_input);

        for (i = 0; i < strlen(user_input); i++) {
            if (user_input[i]!= correct_input[i]) {
                printf("Incorrect!\n");
            } else {
                printf("Correct!\n");
                correct_answers++;
            }
        }

        total_answers += strlen(user_input);
        score += correct_answers;

        correct_input[0] = text[total_answers - 1];
        for (i = 1; i < strlen(text); i++) {
            correct_input[i] = text[i - 1];
        }
    }

    end_time = clock();
    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    printf("Your final score is %d out of %d.\n", score, strlen(text));
    printf("Your typing speed is %d words per minute.\n", (int)(60 * strlen(text) / elapsed_time));

    return 0;
}