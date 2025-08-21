//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int score = 0;
    int correct_answers = 0;
    int wrong_answers = 0;
    int total_answers = 0;
    int time_left = 60;
    int current_level = 1;
    int max_level = 5;
    char word[100];
    char correct_answer[100];
    FILE *file;
    file = fopen("words.txt", "r");
    if(file == NULL) {
        printf("Error: File not found\n");
        exit(1);
    }
    srand(time(NULL));
    while(current_level <= max_level) {
        fgets(word, sizeof(word), file);
        total_answers++;
        if(total_answers % 10 == 0) {
            current_level++;
        }
        printf("Level %d\n", current_level);
        printf("Word: %s\n", word);
        printf("Time left: %d seconds\n", time_left);
        fgets(correct_answer, sizeof(correct_answer), file);
        printf("Correct answer: %s\n", correct_answer);
        char input[100];
        fgets(input, sizeof(input), stdin);
        if(strcmp(input, correct_answer) == 0) {
            printf("Correct!\n");
            correct_answers++;
        } else {
            printf("Incorrect!\n");
            wrong_answers++;
        }
        if(total_answers == 20) {
            printf("Score: %d/%d\n", correct_answers, total_answers);
            printf("Accuracy: %.2f%%\n", (float)correct_answers / total_answers * 100);
            if(current_level == max_level) {
                printf("Congratulations! You have completed the test.\n");
            } else {
                printf("You have reached level %d. Do you want to continue? (y/n)\n", current_level);
                scanf("%s", input);
                if(strcmp(input, "n") == 0) {
                    printf("Test finished.\n");
                    break;
                }
            }
            current_level = 1;
            total_answers = 0;
            correct_answers = 0;
            wrong_answers = 0;
        }
        time_left--;
        if(time_left == 0) {
            printf("Time is up! The correct answer was: %s\n", correct_answer);
            break;
        }
    }
    printf("Your final score is: %d/%d\n", correct_answers, total_answers);
    printf("Your final accuracy is: %.2f%%\n", (float)correct_answers / total_answers * 100);
    if(current_level == max_level) {
        printf("Congratulations! You have completed the test.\n");
    } else {
        printf("Test finished.\n");
    }
    fclose(file);
    return 0;
}