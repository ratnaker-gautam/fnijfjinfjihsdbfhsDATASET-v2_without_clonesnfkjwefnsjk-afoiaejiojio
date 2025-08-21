//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define TIMER_DURATION 60
#define MAX_TEXT_LEN 200
#define NUM_TEXTS 5

const char *sampleTexts[NUM_TEXTS] = {
    "The tranquil sounds of nature can bring peace to our minds.",
    "Time flies like an arrow; fruit flies like a banana.",
    "A journey of a thousand miles begins with a single step.",
    "In the end, we will remember not the words of our enemies, but the silence of our friends.",
    "To be yourself in a world that is constantly trying to make you something else is the greatest accomplishment."
};

void display_instructions() {
    printf("Welcome to the Typing Speed Test!\n");
    printf("You will have %d seconds to type the provided text as accurately as possible.\n", TIMER_DURATION);
    printf("Let's relax our minds and start typing!\n\n");
}

void select_random_text(char *text) {
    int randomIndex = rand() % NUM_TEXTS;
    strcpy(text, sampleTexts[randomIndex]);
}

void start_timer() {
    printf("Press Enter to start the timer...\n");
    while (getchar() != '\n');
    
    for (int i = TIMER_DURATION; i > 0; i--) {
        printf("\rTime remaining: %2d seconds.", i);
        fflush(stdout);
        sleep(1);
    }
    printf("\nTime is up!\n");
}

int main() {
    char typedText[MAX_TEXT_LEN];
    char randomText[MAX_TEXT_LEN];
    int accuracy;
    
    srand(time(NULL));
    
    display_instructions();
    select_random_text(randomText);
    printf("Type the following text:\n");
    printf("\"%s\"\n\n", randomText);
    
    start_timer();
    
    printf("Now, please type the text above and press Enter:\n");
    
    // Clear the input buffer before reading
    while (fgetc(stdin) != '\n');

    fgets(typedText, MAX_TEXT_LEN, stdin);
    
    // Removing trailing newline if present
    if (typedText[strlen(typedText) - 1] == '\n') {
        typedText[strlen(typedText) - 1] = '\0';
    }
      
    // Calculate accuracy
    int correctCharacters = 0;
    for (int i = 0; i < strlen(randomText) && i < strlen(typedText); i++) {
        if (randomText[i] == typedText[i]) {
            correctCharacters++;
        }
    }
    
    accuracy = (correctCharacters * 100) / strlen(randomText);
    
    printf("\nThank you for participating!\n");
    printf("You typed:\n\"%s\"\n", typedText);
    printf("The original text was:\n\"%s\"\n", randomText);
    printf("Your typing accuracy was: %d%%\n", accuracy);
    
    return 0;
}