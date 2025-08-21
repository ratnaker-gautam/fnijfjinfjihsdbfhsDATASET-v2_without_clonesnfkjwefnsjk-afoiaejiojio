//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_ACTIVITIES 10

// Function to greet the user
void greet_user() {
    printf("☕ Welcome to the Virtual Coffee Break Plugin! ☕\n");
    printf("Every 5 minutes, I'll suggest a coffee break activity just for you!\n\n");
}

// Array of fun coffee break activities
const char *activities[MAX_ACTIVITIES] = {
    "1. Dance like nobody is watching! (Especially if your cat is watching!)",
    "2. Make a cup of coffee that could wake the dead!",
    "3. Stare out the window and plot world domination.",
    "4. Chat with your plant. It’s probably lonely!",
    "5. Attempt to juggle three random items from your desk.",
    "6. Organize the random chaos in your mind! (Just kidding, it’s not possible.)",
    "7. Watch a cat video – it’s scientifically proven to reduce stress!",
    "8. Write a haiku about your code. (It will make you feel poetic!)",
    "9. Take a deep breath and channel your inner Zen Master.",
    "10. Go to the kitchen and inspect the fridge. Power to the foodie!"
};

// Function to get a random activity
const char* get_random_activity() {
    srand(time(NULL)); // Seed the random number generator
    int index = rand() % MAX_ACTIVITIES; // Get a random index
    return activities[index]; // Return the corresponding activity
}

// The main plugin function
void run_virtual_coffee_break() {
    greet_user(); // Greet the user

    while(1) {
        sleep(300); // Wait for 5 minutes (300 seconds)
        printf("\n🕒 Time for a coffee break! Here's a suggestion for you:\n");
        const char *activity = get_random_activity();
        printf("💡 %s\n", activity);
    }
}

// The main entry point to the plugin program
int main() {
    // Run the virtual coffee break program
    run_virtual_coffee_break();

    // This will never be reached due to the infinite loop
    return 0; // Just to keep the compiler happy
}