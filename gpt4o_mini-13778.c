//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10

// Function prototypes
void display_intro();
void display_fortune(const char* fortune);
void get_user_name(char* name, int max_len);
int random_fortune_index();

int main() {
    char name[50];
    
    // Introduce the program to the user
    display_intro();
    
    // Get user's name
    get_user_name(name, sizeof(name));
    
    printf("Hello, %s! Ready to know your fortune? Here it comes...\n", name);
    
    // Get a random fortune and display it
    int fortune_index = random_fortune_index();
    
    const char* fortunes[MAX_FORTUNES] = {
        "You will find something you lost soon.",
        "A surprise awaits you around the corner.",
        "You will achieve your goals this year.",
        "Someone will reach out to you unexpectedly.",
        "Your hard work will soon pay off.",
        "Someone close to you is planning a gift.",
        "You will embark on a new adventure shortly.",
        "An old friend will re-enter your life.",
        "Your intuition is strong, trust it.",
        "A major change is coming your way."
    };
    
    display_fortune(fortunes[fortune_index]);
    
    return 0;
}

// Function to display introductory text
void display_intro() {
    printf("*********************************************\n");
    printf("*            << Fortune Teller >>           *\n");
    printf("*********************************************\n");
    printf("* This program will tell you your fortune!  *\n");
    printf("* Simply follow the prompts and enjoy!      *\n");
    printf("*********************************************\n\n");
}

// Function to display the fortune
void display_fortune(const char* fortune) {
    printf("Your fortune is: %s\n", fortune);
    printf("Remember, fortunes can change! It's up to you to make the most of it!\n");
}

// Function to get user's name input
void get_user_name(char* name, int max_len) {
    printf("Please enter your name: ");
    fgets(name, max_len, stdin);
    
    // Remove newline character from input if it's present
    size_t len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0';
    }
}

// Function to generate a random index for fortunes
int random_fortune_index() {
    srand(time(NULL)); // Seed the random number generator
    return rand() % MAX_FORTUNES; // Return a random index
}