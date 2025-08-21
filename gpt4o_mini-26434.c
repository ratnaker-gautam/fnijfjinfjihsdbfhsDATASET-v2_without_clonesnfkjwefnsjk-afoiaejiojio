//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FORTUNE_NUM 10

const char *fortunes[FORTUNE_NUM] = {
    "You will find great success in your endeavors.",
    "Beware of unexpected surprises this week.",
    "Your kindness will lead you to unexpected friendships.",
    "Something you lost will soon resurface.",
    "An opportunity will present itself, be ready!",
    "A stranger will become a great ally.",
    "Expect good news that will change your perspective.",
    "Travel is in your near future.",
    "Your creativity will lead to beautiful outcomes.",
    "Be true to yourself; your instincts will guide you."
};

void display_fortune(int fortune_index) {
    printf("Your fortune: %s\n", fortunes[fortune_index]);
}

int get_random_fortune_index() {
    return rand() % FORTUNE_NUM;
}

void welcome_message() {
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Ask a question about your future, and I will reveal your fortune.\n");
}

void prompt_question() {
    printf("Please enter any question you have about your future:\n");
}

int main() {
    char input[256];
    
    srand(time(NULL));  // Seed random number generator

    welcome_message();
    prompt_question();
    
    fgets(input, sizeof(input), stdin); // Get user's question
    
    // Display a random fortune based on user input
    int fortune_index = get_random_fortune_index();
    display_fortune(fortune_index);

    printf("\nThank you for using the Fortune Teller! Have a great day!\n");
    
    return 0;
}