//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10
#define BUFFER_SIZE 256

// Structure to hold a fortune
typedef struct {
    int id;
    char fortune[BUFFER_SIZE];
} Fortune;

// Function to initialize fortunes
void initializeFortunes(Fortune fortunes[]) {
    fortunes[0].id = 1;
    snprintf(fortunes[0].fortune, BUFFER_SIZE, "A beautiful, smart, and loving person will come into your life.");
    
    fortunes[1].id = 2;
    snprintf(fortunes[1].fortune, BUFFER_SIZE, "Your hard work will soon pay off.");
    
    fortunes[2].id = 3;
    snprintf(fortunes[2].fortune, BUFFER_SIZE, "Expect a pleasant surprise from an old friend.");
    
    fortunes[3].id = 4;
    snprintf(fortunes[3].fortune, BUFFER_SIZE, "You will discover a hidden talent soon.");
    
    fortunes[4].id = 5;
    snprintf(fortunes[4].fortune, BUFFER_SIZE, "A journey is in your future.");
    
    fortunes[5].id = 6;
    snprintf(fortunes[5].fortune, BUFFER_SIZE, "Your dreams are worth pursuing; don’t give up.");
    
    fortunes[6].id = 7;
    snprintf(fortunes[6].fortune, BUFFER_SIZE, "Someone close to you is being deceptive. Be cautious.");
    
    fortunes[7].id = 8;
    snprintf(fortunes[7].fortune, BUFFER_SIZE, "Your patience will be rewarded.");
    
    fortunes[8].id = 9;
    snprintf(fortunes[8].fortune, BUFFER_SIZE, "You will encounter challenges, but they will help you grow.");
    
    fortunes[9].id = 10;
    snprintf(fortunes[9].fortune, BUFFER_SIZE, "Love is just around the corner; keep your heart open.");
}

// Function to get a random fortune
void getRandomFortune(Fortune fortunes[]) {
    srand(time(NULL));
    int randomIndex = rand() % MAX_FORTUNES;
    printf("\nYour fortune: %s\n", fortunes[randomIndex].fortune);
}

int main() {
    Fortune fortunes[MAX_FORTUNES];
    initializeFortunes(fortunes);
    
    char userInput[BUFFER_SIZE];
    
    printf("Welcome to the Calm Fortune Teller!\n");
    printf("The mysteries of the universe await.\n");
    printf("Type 'tell me my fortune' to receive your fortune or 'exit' to quit.\n");
    
    while (1) {
        printf("\n> ");
        fgets(userInput, BUFFER_SIZE, stdin);
        
        // Remove trailing newline character
        userInput[strcspn(userInput, "\n")] = 0;
        
        if (strcmp(userInput, "tell me my fortune") == 0) {
            getRandomFortune(fortunes);
        } else if (strcmp(userInput, "exit") == 0) {
            printf("Thank you for visiting the Calm Fortune Teller. May calmness and clarity guide your path.\n");
            break;
        } else {
            printf("I did not understand that. Please try again.\n");
        }
    }
    
    return 0;
}