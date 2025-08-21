//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 200
#define TEXT "The quick brown fox jumps over the lazy dog."

void start_test();
int validate_input(const char *input);
void calculate_time(clock_t start, clock_t end);
void show_results(double time_taken, int chars_typed);

int main() {
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will need to type the following sentence as quickly as possible:\n\n");
    printf("\"%s\"\n\n", TEXT);
    
    start_test();
    
    printf("\nThank you for participating in the Typing Speed Test!\n");
    return 0;
}

void start_test() {
    char user_input[MAX_LENGTH];
    clock_t start, end;
    
    printf("Press 'Enter' to start...\n");
    getchar();

    start = clock();
    printf("Start typing now:\n");
    fgets(user_input, MAX_LENGTH, stdin);
    end = clock();

    // Removing the trailing newline character from user input 
    user_input[strcspn(user_input, "\n")] = 0;

    if (validate_input(user_input)) {
        double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
        int chars_typed = strlen(user_input);
        show_results(time_taken, chars_typed);
    } else {
        printf("Input did not match the required sentence. Please try again.\n");
        start_test(); // Restart the test if input was invalid
    }
}

int validate_input(const char *input) {
    return strcmp(input, TEXT) == 0;
}

void show_results(double time_taken, int chars_typed) {
    printf("\nResults:\n");
    printf("Time taken: %.2f seconds\n", time_taken);
    
    // Calculate typing speed (in characters per minute)
    double typing_speed = (chars_typed / time_taken) * 60;
    
    printf("Typing Speed: %.2f characters per minute\n", typing_speed);
    printf("You typed %d characters in total.\n", chars_typed);
    
    // Encourage user to improve
    if (typing_speed < 200) {
        printf("Keep practicing and you'll improve your typing skills!\n");
    } else if (typing_speed < 300) {
        printf("Good job! With a little more practice, you can be even faster!\n");
    } else {
        printf("Excellent work! You're quite a fast typist!\n");
    }
}