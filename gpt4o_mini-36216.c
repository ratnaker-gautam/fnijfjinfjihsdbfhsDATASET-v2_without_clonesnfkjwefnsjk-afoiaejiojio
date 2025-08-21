//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 10

// Function prototypes
void display_intro();
void get_user_input(char *name);
void generate_fortune();
void paranoid_fortune();
void random_sleep();

const char *fortunes[NUM_FORTUNES] = {
    "You will soon receive a mysterious message.",
    "Beware of shadows in the corner of your eye.",
    "Trust no one, not even yourself.",
    "The stars are watching you. Pay attention.",
    "Take caution, for danger lurks where you least expect it.",
    "An unexpected visitor will knock on your door at night.",
    "Your dreams hold secrets; unravel them before it's too late.",
    "In silence, the truth will reveal itself.",
    "A fortune cookie holds the key to your future.",
    "Someone close is hiding something from you."
};

int main() {
    char name[100];

    display_intro();
    get_user_input(name);
    paranoid_fortune();
    generate_fortune();
    random_sleep();

    return 0;
}

void display_intro() {
    printf("--------------------------------------------------\n");
    printf("               PARANOID FORTUNE TELLER           \n");
    printf("--------------------------------------------------\n");
    printf("Welcome, seeker of truth! What lies ahead?\n");
}

void get_user_input(char *name) {
    printf("Enter your name: ");
    fgets(name, 100, stdin);
    // Remove newline character
    name[strcspn(name, "\n")] = 0;
    printf("Hello, %s. Let's unveil your fortune...\n", name);
}

void generate_fortune() {
    // Seed the random number generator
    srand(time(NULL));
    
    // Generate a random index to select a fortune
    int random_index = rand() % NUM_FORTUNES;
    
    printf("Your fortune: %s\n", fortunes[random_index]);
}

void paranoid_fortune() {
    printf("Paranoid thoughts whisper in your ear...\n");
    printf("Did you check the doors? Are the windows secure?\n");
    printf("Remember, things may not be what they seem...\n");
    printf("Watch your back! Someone could be plotting!\n");
}

void random_sleep() {
    // Generate a random sleep duration between 1 and 3 seconds
    int sleep_duration = (rand() % 3) + 1;
    printf("Pausing for %d second(s)...\n", sleep_duration);
    sleep(sleep_duration);
}