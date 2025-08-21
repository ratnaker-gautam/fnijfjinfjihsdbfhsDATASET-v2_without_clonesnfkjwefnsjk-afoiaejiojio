//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_LENGTH 256

void display_intro();
void generate_fortune(char *fortune);
void get_user_name(char *name);
void offer_fortune(char *name, char *fortune);
void wait_for_user_input();

int main() {
    srand(time(NULL)); // Seed random number generator
    char user_name[MAX_LENGTH];
    char fortune[MAX_LENGTH];

    display_intro();
    get_user_name(user_name);
    generate_fortune(fortune);
    offer_fortune(user_name, fortune);
    wait_for_user_input();

    return 0;
}

void display_intro() {
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("I can tell you your fortune based on a random selection.\n");
    printf("Get ready to discover what the future holds for you...\n\n");
}

void generate_fortune(char *fortune) {
    const char *fortunes[MAX_FORTUNES] = {
        "You will find happiness in unexpected places.",
        "A new opportunity will come your way soon.",
        "An old friend will re-enter your life.",
        "You will achieve your goals if you stay focused.",
        "A journey awaits you, be prepared for an adventure.",
        "Someone will give you good advice.",
        "You will soon meet someone who inspires you.",
        "Expect the unexpected, change is coming.",
        "You will discover a hidden talent.",
        "A positive mindset will bring positive outcomes."
    };
    
    // Randomly select a fortune
    int random_index = rand() % MAX_FORTUNES;
    strncpy(fortune, fortunes[random_index], MAX_LENGTH);
    fortune[MAX_LENGTH - 1] = '\0'; // Ensure null termination
}

void get_user_name(char *name) {
    printf("Please enter your name: ");
    fgets(name, MAX_LENGTH, stdin);
    name[strcspn(name, "\n")] = 0; // Remove newline character
}

void offer_fortune(char *name, char *fortune) {
    printf("\nHello, %s! Here is your fortune:\n", name);
    printf("\"%s\"\n\n", fortune);
}

void wait_for_user_input() {
    printf("Press Enter to exit the Fortune Teller...");
    getchar(); // Wait for user to press Enter
}