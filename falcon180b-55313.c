//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    char test_string[] = "The quick brown fox jumps over the lazy dog. ";
    int test_string_length = strlen(test_string);
    int correct_chars = 0;
    int incorrect_chars = 0;
    int total_chars = 0;
    int max_speed = 0;
    int max_accuracy = 0;
    int current_speed = 0;
    int current_accuracy = 0;
    int num_tests = 5;
    int test_duration = 30;
    int i, j;
    clock_t start_time, end_time;
    double test_time;
    char user_input[100];
    for (i = 0; i < num_tests; i++) {
        printf("Test %d: \n", i + 1);
        printf("Test string: %s\n", test_string);
        start_time = clock();
        fgets(user_input, 100, stdin);
        end_time = clock();
        test_time = ((double) end_time - start_time) / CLOCKS_PER_SEC;
        current_speed = (int) (test_string_length / test_time);
        current_accuracy = (int) ((double) correct_chars / test_string_length * 100);
        if (current_speed > max_speed) {
            max_speed = current_speed;
        }
        if (current_accuracy > max_accuracy) {
            max_accuracy = current_accuracy;
        }
        total_chars += strlen(user_input);
        for (j = 0; j < strlen(user_input); j++) {
            if (user_input[j] == test_string[j]) {
                correct_chars++;
            } else {
                incorrect_chars++;
            }
        }
        printf("Your speed for this test was %d characters per second.\n", current_speed);
        printf("Your accuracy for this test was %d%%.\n", current_accuracy);
        printf("\n");
    }
    printf("Your average speed was %d characters per second.\n", total_chars / num_tests);
    printf("Your average accuracy was %d%%.\n", (int) ((double) correct_chars / test_string_length * num_tests * 100));
    printf("Your maximum speed was %d characters per second.\n", max_speed);
    printf("Your maximum accuracy was %d%%.\n", max_accuracy);
    return 0;
}