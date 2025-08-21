//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_CHAR 1000
#define INTRO "Welcome, dear heart, to the typing speed test of love.\n"\
               "In this whimsical journey, your fingers will dance upon the keys,\n"\
               "And the poetry of your thoughts will flow like a gentle breeze.\n\n"

#define PROMPT "Type the passage below as swiftly as you can:\n\n"

const char *text = "In the tender dusk, where silence envelops the land,\n"
                   "A whisper of love lingers, like the touch of a gentle hand.\n"
                   "Let your fingers glide with grace, as if they were a soft caress,\n"
                   "In this moment of unity, let the world fade and bless.\n";

void clear_screen() {
    // Clear the terminal screen
    printf("\033[H\033[J");
}

void display_intro() {
    printf("%s", INTRO);
    sleep(2);
    clear_screen();
}

void display_text() {
    printf("%s", PROMPT);
    printf("%s\n", text);
    printf("\nPress ENTER to start...\n");
    getchar();
}

double calculate_speed(int character_count, double time_taken) {
    // Calculate typing speed in words per minute
    return (character_count / 5.0) / (time_taken / 60.0);
}

int main() {
    char input[MAX_CHAR];
    int text_length = strlen(text);
    double start_time, end_time;
    
    display_intro(); // Enthralling introduction to the test
    display_text();  // Display the text to be typed
    
    // Start the clock
    start_time = clock();
    
    // Capture the user's input
    printf("Your typing starts now...\n\n");
    fgets(input, MAX_CHAR, stdin); // Read user input
    
    // Stop the clock
    end_time = clock();
    
    // Calculate the time taken in seconds
    double time_taken = (end_time - start_time) / CLOCKS_PER_SEC;
    
    // Length of input remove the new line if exists
    int input_length = strlen(input);
    if (input[input_length - 1] == '\n') {
        input[input_length - 1] = '\0';
    }

    // Compare input with text and calculate accuracy
    int errors = 0;
    for (int i = 0; i < text_length; i++) {
        if (input[i] != text[i]) {
            errors++;
        }
    }

    double speed = calculate_speed(text_length, time_taken);
    
    clear_screen();
    printf("Ah, the moments have passed...\n");
    printf("You typed: %s\n", input);
    printf("Errors made: %d\n", errors);
    
    printf("Time taken: %.2f seconds\n", time_taken);
    printf("Your typing speed is: %.2f words per minute.\n", speed);
    
    // The romantic finale
    if (errors == 0) {
        printf("\nA flawless performance, as pure as the moonlight!\n");
    } else {
        printf("\nNo love is perfect, but each error is a step towards growth.\n");
    }
    
    printf("Thank you for sharing this moment with me...\n");
    printf("May your fingers forever dance on the keys of love.\n");
    
    return 0;
}