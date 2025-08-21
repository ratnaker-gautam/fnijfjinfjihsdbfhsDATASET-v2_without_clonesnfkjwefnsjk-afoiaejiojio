//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10
#define NAME_LEN 50

void print_welcome_message() {
    printf("Welcome to the C Automated Fortune Teller!\n");
    printf("Enter your name, and I will reveal your fortune!\n");
}

void get_user_name(char *name) {
    printf("What's your name? ");
    fgets(name, NAME_LEN, stdin);
    name[strcspn(name, "\n")] = 0;  // Remove trailing newline
}

void tell_fortune(const char *name) {
    const char *fortunes[MAX_FORTUNES] = {
        "You will find great success in your career!",
        "Love is in your future, be open to it!",
        "Adventure awaits you, take the leap!",
        "Financial stability is not far away!",
        "An old friend will reconnect with you soon.",
        "A new hobby will bring you joy.",
        "You will achieve your goals if you stay focused.",
        "Unexpected news will bring you happiness!",
        "You will help someone in need and it will be rewarding.",
        "Trust your instincts; they will guide you well."
    };

    // Seed random number generator
    srand(time(NULL));
    int random_index = rand() % MAX_FORTUNES;

    printf("%s, your fortune is: %s\n", name, fortunes[random_index]);
}

void play_again() {
    char choice;
    printf("Would you like to know another fortune? (y/n): ");
    while (1) {
        choice = getchar();
        if (choice == 'y' || choice == 'Y') {
            getchar(); // clear newline
            return;
        } else if (choice == 'n' || choice == 'N') {
            printf("Thank you for using the C Automated Fortune Teller! Goodbye!\n");
            exit(0);
        }
        printf("Please enter 'y' or 'n': ");
        while(getchar() != '\n'); // clear buffer
    }
}

int main() {
    char user_name[NAME_LEN];
    char continue_game;

    print_welcome_message();

    while (1) {
        get_user_name(user_name);
        tell_fortune(user_name);
        play_again();
    }

    return 0;
}