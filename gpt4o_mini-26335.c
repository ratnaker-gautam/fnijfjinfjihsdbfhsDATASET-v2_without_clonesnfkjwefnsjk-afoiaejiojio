//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LENGTH 256
#define NUM_TESTS 5

void clearScreen(){
    // Clearing the screen
    printf("\033[H\033[J");
}

void displayInstructions(){
    // Instructions for the user
    printf("*****************************************\n");
    printf("              Typing Speed Test           \n");
    printf("*****************************************\n");
    printf("Instructions:\n");
    printf("1. You will be presented with a random phrase.\n");
    printf("2. Type the phrase as fast as you can.\n");
    printf("3. Your time will be recorded.\n");
    printf("4. Press 'Enter' when you finish typing.\n");
    printf("5. Repeat this process for %d phrases.\n", NUM_TESTS);
    printf("*****************************************\n");
    printf("Press 'Enter' to start...\n");
}

void generateRandomPhrase(char *phrase){
    const char *phrases[] = {
        "The quick brown fox jumps over the lazy dog.",
        "A journey of a thousand miles begins with a single step.",
        "To be or not to be, that is the question.",
        "All that glitters is not gold.",
        "In the middle of difficulty lies opportunity."
    };
    int index = rand() % (sizeof(phrases) / sizeof(phrases[0]));
    strcpy(phrase, phrases[index]);
}

void typingTest(){
    char phrase[MAX_LENGTH];
    char userInput[MAX_LENGTH];
    time_t start, end;

    for(int i = 0; i < NUM_TESTS; i++){
        clearScreen();
        generateRandomPhrase(phrase);
        printf("Test %d:\n", i + 1);
        printf("Type the following phrase:\n");
        printf("\"%s\"\n", phrase);
        
        time(&start);
        
        // Get user input
        fgets(userInput, MAX_LENGTH, stdin);
        
        time(&end);
        
        // Check for matching input
        if(strcmp(userInput, phrase) == 0){
            double seconds = difftime(end, start);
            printf("Well done! You took %.2f seconds.\n", seconds);
        } else {
            printf("Oops! Your input didn't match.\n");
            printf("You typed: \"%s\"\n", userInput);
            printf("Expected: \"%s\"\n", phrase);
        }

        printf("Press 'Enter' to continue to the next phrase...\n");
        getchar();  // Wait for user to press Enter
    }
}

int main(){
    srand(time(NULL)); // Seed the random number generator
    clearScreen();
    displayInstructions();
    getchar(); // Wait for user to press Enter to start
    typingTest();
    
    clearScreen();
    printf("Thank you for participating in the typing speed test!\n");
    printf("Keep practicing your typing skills!\n");
    
    return 0;
}