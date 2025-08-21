//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_LENGTH 256

void display_welcome_message();
void display_fortunes(char fortunes[][MAX_LENGTH], int count);
void tell_fortune(char fortunes[][MAX_LENGTH], int count);
void get_user_name(char *name, int max_length);

int main() {
    char fortunes[MAX_FORTUNES][MAX_LENGTH] = {
        "You will find joy in unexpected places.",
        "A long-awaited adventure is on the horizon.",
        "Your curiosity will lead you to great discoveries.",
        "Good fortune is coming your way - be ready to embrace it.",
        "Don't be afraid to take the leap; the net will appear.",
        "Your hard work will soon bear fruit.",
        "An old friend will provide you with valuable insight.",
        "A surprise will change your perspective positively.",
        "Trust your intuition - it knows the path.",
        "The stars are aligned for you today."
    };

    char user_name[50];

    srand(time(NULL));  // Seed for random number generation

    display_welcome_message();
    get_user_name(user_name, sizeof(user_name));
    
    tell_fortune(fortunes, MAX_FORTUNES);

    return 0;
}

void display_welcome_message() {
    printf("********************************\n");
    printf("*   Welcome to the Fortune     *\n");
    printf("*          Teller              *\n");
    printf("********************************\n\n");
    printf("You are about to uncover the mysteries of your future...\n\n");
}

void display_fortunes(char fortunes[][MAX_LENGTH], int count) {
    printf("Here are some possible fortunes:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", i + 1, fortunes[i]);
    }
    printf("\n");
}

void tell_fortune(char fortunes[][MAX_LENGTH], int count) {
    int random_index = rand() % count;  // Generate a random index
    printf("Your fortune is: %s\n", fortunes[random_index]);
}

void get_user_name(char *name, int max_length) {
    printf("Please enter your name: ");
    fgets(name, max_length, stdin); // Get user input
    name[strcspn(name, "\n")] = 0;  // Remove the trailing newline character
    printf("Hello, %s! Ready to know your fortune?\n\n", name);
}