//Falcon2-11B DATASET v1.0 Category: Typing Speed Test ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

int main() {
    char input[100];
    int i, j, score;
    char *correct_answer;
    clock_t start, end;

    printf("Welcome to the C Typing Speed Test!\n");
    printf("Press any key to begin...\n");
    getchar();

    // Set up the input string
    srand(time(NULL));
    for (i = 0; i < 100; i++) {
        input[i] = 'a' + rand() % 26;
    }
    correct_answer = input;

    // Start the timer
    start = clock();

    // Display the input string
    printf("Input string:\n");
    for (i = 0; i < strlen(input); i++) {
        printf("%c", input[i]);
    }
    printf("\n");

    // Wait for user input
    for (i = 0; i < strlen(input); i++) {
        scanf("%c", &input[i]);
    }

    // Stop the timer
    end = clock();

    // Calculate the score
    score = (end - start) / CLOCKS_PER_SEC;

    // Display the score
    printf("Your score is: %d words per minute!\n", score * 100);

    // Display the correct answer
    printf("Correct answer:\n");
    for (i = 0; i < strlen(correct_answer); i++) {
        printf("%c", correct_answer[i]);
    }
    printf("\n");

    return 0;
}