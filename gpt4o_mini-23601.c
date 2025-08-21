//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_CHARS 256
#define TEST_DURATION 30

void display_welcome_message() {
    printf("===================================\n");
    printf("   Welcome to the Sherlock Holmes  \n");
    printf("       Typing Speed Test!         \n");
    printf("===================================\n");
    printf("Your mission: Type the given text as fast as you can!\n");
    printf("You have %d seconds to complete your task.\n\n", TEST_DURATION);
    printf("Good luck, and may your typing be as swift as Sherlock's mind!\n\n");
}

void provide_test_text(char test_text[]) {
    strcpy(test_text, "To Sherlock Holmes she is always the woman. I have seldom heard him mention her in his own words ");
    strcat(test_text, "but he has unconsciously impressed me with a sense of her uniqueness. ");
    strcat(test_text, "My dear Watson, I am not a fan of subtlety, nor am I fond of idle chatter! ");
    strcat(test_text, "Yet, in this precise moment, the writing of this very text awaits your fingers' embrace.");
}

void start_typing_test(char test_text[]) {
    char user_input[MAX_CHARS];
    time_t start_time, end_time;
    int elapsed_time = 0;

    printf("Your text:\n");
    printf("%s\n", test_text);
    printf("Start typing now:\n");

    time(&start_time);
    while (elapsed_time < TEST_DURATION) {
        printf("> ");
        fflush(stdout);
        fgets(user_input, MAX_CHARS, stdin);
        user_input[strcspn(user_input, "\n")] = 0; // Remove newline character
        
        if (strcmp(user_input, test_text) == 0) {
            printf("Excellent! You've typed the text correctly.\n");
            break;
        } else {
            printf("That's not quite right. Keep going...\n");
        }
        
        time(&end_time);
        elapsed_time = difftime(end_time, start_time);
    }

    if (elapsed_time >= TEST_DURATION) {
        printf("Time's up! You weren't able to type it correctly.\n");
    }
}

int calculate_wpm(int num_chars, int time_in_minutes) {
    if (time_in_minutes == 0) return 0;
    return (num_chars / 5) / time_in_minutes;
}

void summarize_performance(int num_chars, int elapsed_time) {
    int time_in_minutes = elapsed_time / 60;
    int wpm = calculate_wpm(num_chars, time_in_minutes);
    
    printf("\n===================================\n");
    printf("   Performance Summary             \n");
    printf("===================================\n");
    printf("Total Characters Typed: %d\n", num_chars);
    printf("Total Time Taken: %d seconds\n", elapsed_time);
    printf("Your typing speed: %d WPM\n", wpm);
    printf("===================================\n");
}

int main() {
    char test_text[MAX_CHARS];
    int chars_typed = 0;

    display_welcome_message();
    provide_test_text(test_text);
    start_typing_test(test_text);
    
    // Calculate characters typed (for demonstration let's say user typed 200 characters)
    chars_typed = strlen(test_text); // Here you can set the number of characters they actually typed
    
    summarize_performance(chars_typed, TEST_DURATION);

    return 0;
}