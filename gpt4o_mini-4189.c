//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024

void display_instructions() {
    printf("\nWelcome to the Love Letter Typing Speed Test!\n");
    printf("You will be given a romantic excerpt to type.\n");
    printf("Your typing speed will be calculated in words per minute (WPM).\n");
    printf("Let your fingers dance and express your love!\n\n");
}

void romantic_excerpt(char *excerpt) {
    strcpy(excerpt,
           "In the garden of dreams, where roses bloom, "
           "I find the whispers of your heart's sweet tune. "
           "With every breath, the stars align, "
           "A cosmic dance, our souls entwined. "
           "Oh, the gentle wind carries your scent, "
           "As time stands still, my heart is bent. "
           "Words unspoken, yet deeply felt, "
           "In your embrace, my fears do melt. "
           "Let us write our future, together we'll soar, "
           "In this love story, forever encore.\n");
}

int main() {
    char excerpt[MAX_LENGTH];
    romantic_excerpt(excerpt);
    
    display_instructions();
    
    printf("Here is your excerpt:\n");
    printf("%s\n", excerpt);
    
    printf("Press Enter when you are ready to start typing...\n");
    getchar();  // Wait for user to press Enter

    clock_t start_time = clock();
    
    char user_input[MAX_LENGTH];
    printf("\nType the excerpt below:\n\n");
    
    // Clear the screen for a clean start
    printf("\033[H\033[J");
    
    printf("%s\n\n", excerpt);
    
    // Start typing
    if (fgets(user_input, MAX_LENGTH, stdin) != NULL) {
        clock_t end_time = clock();
        
        // Calculate time taken in seconds
        double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;
        
        // Count words in user input
        int word_count = 0;
        char *token = strtok(user_input, " \n");
        while (token != NULL) {
            word_count++;
            token = strtok(NULL, " \n");
        }
        
        // Calculate speed in words per minute (WPM)
        double wpm = (word_count / time_taken) * 60;

        printf("\nYour typing speed is: %.2f words per minute.\n", wpm);
        
        // Check user input against excerpt
        if (strcmp(user_input, excerpt) == 0) {
            printf("Congratulations! You typed it perfectly! 🎉\n");
        } else {
            printf("Almost there! But it seems there were some differences.\n");
        }
        
    } else {
        printf("An error occurred while reading input.\n");
    }

    printf("\nThank you for participating in this romantic typing journey!\n");
    return 0;
}