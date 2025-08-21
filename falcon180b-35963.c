//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

int main() {
    char text[] = "Love is patient, love is kind. It does not envy, it does not boast, it is not proud. It does not dishonor others, it is not self-seeking, it is not easily angered, it keeps no record of wrongs. Love does not delight in evil but rejoices with the truth. It always protects, always trusts, always hopes, always perseveres.";
    int length = strlen(text);
    int correct = 0, incorrect = 0;
    int total = 0;
    double wpm = 0.0;
    int start_time, end_time;
    char user_input[100];
    srand(time(NULL));
    int rand_index = rand() % length;
    char rand_char = text[rand_index];
    tolower(rand_char);

    printf("Welcome to the Love Typing Speed Test!\n");
    printf("Press enter to begin...\n");
    scanf("%s", user_input);

    start_time = clock();
    while (1) {
        printf("Type %c to continue...\n", rand_char);
        fflush(stdout);
        scanf("%s", user_input);
        if (tolower(user_input[0])!= rand_char) {
            incorrect++;
        } else {
            correct++;
        }
        total++;
        if (total >= length) {
            break;
        }
        rand_index = rand() % length;
        rand_char = text[rand_index];
        tolower(rand_char);
    }
    end_time = clock();

    wpm = (double)total / (end_time - start_time) * 60;

    printf("\nYou have completed the Love Typing Speed Test!\n");
    printf("You typed %d characters correctly and %d incorrectly.\n", correct, incorrect);
    printf("Your typing speed is %.2f words per minute.\n", wpm);

    return 0;
}