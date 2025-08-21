//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LENGTH 256
#define NUM_TESTS 5

const char *sentences[NUM_TESTS] = {
    "In the neon-lit streets of the megacity, shadows whisper secrets.",
    "Cybernetic enhancements are the new currency of survival.",
    "The rain-soaked sidewalks glisten under the shimmering glow of holograms.",
    "In this digital dystopia, every keystroke could be your last.",
    "Hackers dance on the edge of the mainframe, unseen yet omnipresent."
};

// Function to clear the screen
void clear_screen() {
    printf("\033[H\033[J");
}

// Function to get the current time in seconds
double get_current_time() {
    struct timeval time;
    gettimeofday(&time, NULL);
    return time.tv_sec + time.tv_usec / 1000000.0;
}

// Function for the typing test
void typing_test(const char *sentence) {
    char input[MAX_LENGTH];
    clear_screen();
    
    printf("Type the following sentence as fast as you can:\n\n");
    printf("%s\n\n", sentence);
    printf("Start typing now:\n");

    double start_time = get_current_time();
    
    // Get user input
    fgets(input, sizeof(input), stdin);
    double end_time = get_current_time();

    // Calculate time taken
    double time_taken = end_time - start_time;

    // Remove the newline character from input
    input[strcspn(input, "\n")] = 0;

    // Compare the user's input with the original sentence
    if (strcmp(input, sentence) == 0) {
        printf("Perfect! You typed the sentence correctly.\n");
    } else {
        printf("Oops! Your input didn't match the original sentence.\n");
    }

    printf("Time taken: %.2f seconds\n", time_taken);
    printf("Typing speed: %.2f characters per minute\n", 
        (double)strlen(input) / time_taken * 60);
    printf("\nPress Enter to continue...\n");
    getchar();
}

// Function to run the typing speed test
void run_test() {
    for (int i = 0; i < NUM_TESTS; i++) {
        typing_test(sentences[i]);
    }
}

int main() {
    clear_screen();
    
    printf("====================================\n");
    printf("       CYBERPUNK TYPING TEST       \n");
    printf("====================================\n");
    printf("Welcome, Deckers. Ready your fingers.\n");
    printf("You will face a series of typing challenges.\n");
    printf("Each challenge will test your speed and accuracy.\n");
    printf("Survive, type, and escape the digital realm.\n");
    printf("Press Enter to begin...\n");
    getchar();

    run_test();

    clear_screen();
    printf("You have completed the Cyberpunk Typing Test.\n");
    printf("Return to the shadows. The city awaits.\n");
    
    return 0;
}