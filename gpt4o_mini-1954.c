//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNE 10

void display_intro() {
    printf("**************************************\n");
    printf("**      Welcome to the Fortune     **\n");
    printf("**          Teller Program!        **\n");
    printf("**************************************\n");
    printf("Let me gaze into my crystal ball...\n");
    printf("And reveal the secrets of your destiny!\n\n");
}

void display_fortunes(char fortunes[][100], int count) {
    printf("Here are your potential fortunes:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, fortunes[i]);
    }
}

void get_input(char *name) {
    printf("What is your name, dear seeker of knowledge? ");
    fgets(name, 100, stdin);
    name[strcspn(name, "\n")] = 0; // Remove the newline character
}

void get_future_advice(char *fortune) {
    printf("\nLet me think...\n");
    sleep(2); // Adds a dramatic pause

    printf("Your fortune is...\n");
    sleep(2); // Adds a dramatic pause
    printf("\"%s\"\n", fortune);
}

int main() {
    char fortunes[MAX_FORTUNE][100] = {
        "You will find happiness in unexpected places.",
        "A great opportunity is just around the corner.",
        "Beware of gossip; it may lead you astray.",
        "Travel is in your future, so start packing!",
        "You will discover new love soon.",
        "Hard work will pay off in ways you cannot imagine.",
        "Expect an exciting surprise this week!",
        "Your intuition is strong; trust it.",
        "Change is coming; embrace it with open arms.",
        "An old friend will reach out to you."
    };

    srand(time(NULL));  // Seed the random number generator
    
    display_intro();

    char name[100];
    get_input(name);

    int fortune_index = rand() % MAX_FORTUNE; // Get a random fortune
    get_future_advice(fortunes[fortune_index]);

    printf("\nThank you for visiting, %s! May fortune smile upon you! 😊\n", name);
    printf("**************************************\n");

    return 0;
}