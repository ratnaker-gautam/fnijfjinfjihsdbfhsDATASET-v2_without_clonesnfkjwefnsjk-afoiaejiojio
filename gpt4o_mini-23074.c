//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_INPUT 100
#define NAME_LEN 50

// Fortune struct to hold fortunes and their corresponding responses
typedef struct {
    char fortune[MAX_INPUT];
} Fortune;

// Function prototypes
void initializeFortunes(Fortune* fortunes);
void getUserName(char* name);
void getUserQuestion(char* question);
void displayFortune(const Fortune* fortunes, int index);

int main() {
    Fortune fortunes[MAX_FORTUNES];
    char userName[NAME_LEN];
    char userQuestion[MAX_INPUT];
    int randomIndex;

    // Seed the random number generator
    srand(time(NULL));

    // Initialize fortunes
    initializeFortunes(fortunes);

    // Get user's name
    getUserName(userName);

    // Get user's question
    getUserQuestion(userQuestion);

    // Generate a random index
    randomIndex = rand() % MAX_FORTUNES;

    // Display the fortune
    printf("\n%s, your fortune for the question \"%s\" is:\n", userName, userQuestion);
    displayFortune(fortunes, randomIndex);

    return 0;
}

// Function to initialize the fortunes
void initializeFortunes(Fortune* fortunes) {
    // Array of fortune messages
    const char* messages[MAX_FORTUNES] = {
        "You will find great happiness soon.",
        "Beware of unexpected changes in your life.",
        "An old friend will contact you shortly.",
        "Success lies ahead if you are open to new opportunities.",
        "A new adventure is on the horizon.",
        "You will discover a hidden talent very soon.",
        "Your kindness will lead to an unexpected reward.",
        "Do not be afraid to take that next step.",
        "A life-changing decision is on the way.",
        "Your hard work will soon pay off."
    };

    // Copy messages into the fortunes array
    for (int i = 0; i < MAX_FORTUNES; i++) {
        strncpy(fortunes[i].fortune, messages[i], MAX_INPUT);
    }
}

// Function to get the user's name
void getUserName(char* name) {
    printf("Welcome to the Fortune Teller!\n");
    printf("Please enter your name: ");
    fgets(name, NAME_LEN, stdin);
    // Remove newline character from input
    name[strcspn(name, "\n")] = 0;
}

// Function to get the user's question
void getUserQuestion(char* question) {
    printf("Please enter your question: ");
    fgets(question, MAX_INPUT, stdin);
    // Remove newline character from input
    question[strcspn(question, "\n")] = 0;
}

// Function to display the selected fortune
void displayFortune(const Fortune* fortunes, int index) {
    printf("%s\n", fortunes[index].fortune);
}