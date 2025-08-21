//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT 100

void display_intro() {
    printf("Welcome to 'Neon Shadows', a Cyberpunk Text-Based Adventure!\n");
    printf("In the year 2099, mega-corporations control the city of Neotrend.\n");
    printf("You are a hacker trying to make a name for yourself in the underbelly of this digital dystopia.\n");
    printf("Your choices dictate your fate. Choose wisely.\n\n");
}

void start_game() {
    char input[MAX_INPUT];
    int choice;
    printf("You find yourself in a dark alley, neon lights flickering overhead.\n");
    printf("1. Explore the Alley\n");
    printf("2. Hack a nearby terminal\n");
    printf("3. Visit the Black Market\n");
    printf("What do you want to do? [1-3]: ");
    fgets(input, MAX_INPUT, stdin);
    choice = atoi(input);

    switch (choice) {
        case 1:
            explore_alley();
            break;
        case 2:
            hack_terminal();
            break;
        case 3:
            visit_black_market();
            break;
        default:
            printf("Invalid choice! Please try again.\n");
            start_game();
            break;
    }
}

void explore_alley() {
    char input[MAX_INPUT];
    printf("You cautiously move deeper into the alley, hearing sounds of graffiti artists at work.\n");
    printf("1. Talk to the artists\n");
    printf("2. Move further away\n");
    printf("What do you want to do? [1-2]: ");
    fgets(input, MAX_INPUT, stdin);
    int choice = atoi(input);

    if (choice == 1) {
        printf("The artists share intel about a hidden data vault nearby!\n");
        printf("Do you want to:\n");
        printf("1. Investigate the vault\n");
        printf("2. Ignore the advice\n");
        printf("Choose your action: ");
        fgets(input, MAX_INPUT, stdin);
        choice = atoi(input);

        if (choice == 1) {
            printf("You found the vault and successfully hacked it! You gained access to sensitive corporate info!\n");
        } else {
            printf("You walk away, missing a big opportunity. Better luck next time!\n");
        }
    } else {
        printf("You exit the alley and find yourself on a busy street. It's time to rethink your strategy.\n");
    }
    play_again();
}

void hack_terminal() {
    char input[MAX_INPUT];
    printf("You find a terminal buzzing with life. It's risky but you might gain valuable data.\n");
    printf("1. Attempt to hack\n");
    printf("2. Leave it alone\n");
    printf("What do you want to do? [1-2]: ");
    fgets(input, MAX_INPUT, stdin);
    int choice = atoi(input);

    if (choice == 1) {
        printf("You hack the terminal successfully! You receive a message about a secret meeting!\n");
        printf("Do you want to:\n");
        printf("1. Attend the meeting\n");
        printf("2. Stay away\n");
        printf("Choose your action: ");
        fgets(input, MAX_INPUT, stdin);
        choice = atoi(input);

        if (choice == 1) {
            printf("At the meeting, you unveil a corporate conspiracy. You've become a hero!\n");
        } else {
            printf("You missed a chance to expose the truth. Keep your eyes open next time!\n");
        }
    } else {
        printf("You walk away, but the terminal keeps its secrets.\n");
    }
    play_again();
}

void visit_black_market() {
    char input[MAX_INPUT];
    printf("You step into the Black Market, the air thick with the smell of spices and tech.\n");
    printf("1. Buy illegal software\n");
    printf("2. Chat with the dealer for info\n");
    printf("What do you want to do? [1-2]: ");
    fgets(input, MAX_INPUT, stdin);
    int choice = atoi(input);

    if (choice == 1) {
        printf("You buy an advanced hacking tool! Your hacking skills have improved!\n");
    } else {
        printf("The dealer spills some rumors about a corporate espionage operation. A risky venture awaits!\n");
        printf("Do you want to:\n");
        printf("1. Join the operation\n");
        printf("2. Ignore the rumors\n");
        printf("Choose your action: ");
        fgets(input, MAX_INPUT, stdin);
        choice = atoi(input);

        if (choice == 1) {
            printf("You joint the operation and uncover major secrets. You are now a legend in the hacking community!\n");
        } else {
            printf("Sometimes it's better to stay safe. The shadows keep their mysteries.\n");
        }
    }
    play_again();
}

void play_again() {
    char input[MAX_INPUT];
    printf("Do you want to play again? (yes/no): ");
    fgets(input, MAX_INPUT, stdin);
    if (strncmp(input, "yes", 3) == 0) {
        start_game();
    } else {
        printf("Thank you for playing 'Neon Shadows'. Live to hack another day!\n");
        exit(0);
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    display_intro();
    start_game();
    return 0;
}