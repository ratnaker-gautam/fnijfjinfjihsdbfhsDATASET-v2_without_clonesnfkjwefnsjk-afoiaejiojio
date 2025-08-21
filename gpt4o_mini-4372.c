//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void clear_screen() {
    printf("\033[H\033[J");
}

void print_intro() {
    printf("Welcome to the Wacky Adventure Game!\n");
    printf("You are a plucky hero on a quest to find the missing socks of the universe!\n");
    printf("You will encounter strange creatures, silly decisions, and sock-related dilemmas.\n");
    printf("Let’s begin!\n");
}

void encounter_socks(int* sock_counter) {
    printf("You found a mysterious pile of socks!\n");
    printf("What will you do? \n");
    printf("1. Dig in and find a matching pair.\n");
    printf("2. Call in a sock-sniffer dog.\n");
    printf("3. Leave them and pretend you never saw anything.\n");

    char choice[10];
    fgets(choice, sizeof(choice), stdin);
    switch (choice[0]) {
        case '1':
            printf("You dig through the socks and find a matching pair! Hooray!\n");
            (*sock_counter) += 2; // Gain 2 socks
            break;
        case '2':
            printf("The sock-sniffer dog runs in circles and finds... a pizza slice?\n");
            break;
        case '3':
            printf("You quickly look away and pretend you didn’t see those socks. Dodged!\n");
            break;
        default:
            printf("Confused by your choice, the socks give you a bewildered stare.\n");
            break;
    }
}

void encounter_monster(int* sock_counter) {
    printf("Oh no! A ferocious Sock Monster appears!\n");
    printf("It demands to know how many socks you have.\n");
    printf("What will you tell it? \n");
    printf("1. Tell the truth.\n");
    printf("2. Lie and say you have none.\n");
    printf("3. Tell it that you have a whole sock factory.\n");

    char choice[10];
    fgets(choice, sizeof(choice), stdin);
    switch (choice[0]) {
        case '1':
            printf("The Sock Monster is impressed by your honesty! It spares you.\n");
            break;
        case '2':
            printf("The Sock Monster laughs so hard it trips and falls into a sock pit! You escape!\n");
            break;
        case '3':
            printf("The Sock Monster demands a factory tour and you’re suddenly its new employee!\n");
            break;
        default:
            printf("Your indecisiveness angers the Sock Monster and it chases you away!\n");
            break;
    }
}

int main() {
    char name[50];
    int sock_counter = 0;

    clear_screen();
    print_intro();

    printf("Before we start, what is your courageous name?\n");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0; // remove newline from input

    while (1) {
        printf("\n--- Location: The Silly Land of Lost Socks ---\n");
        printf("You have %d socks in your inventory.\n", sock_counter);
        printf("What do you want to do?\n");
        printf("1. Explore the Sock Forest.\n");
        printf("2. Talk to the Dancing Sock.\n");
        printf("3. Try to knit a crazy sock creature.\n");
        printf("4. Check your sock status.\n");
        printf("5. Exit the game.\n");

        char choice[10];
        fgets(choice, sizeof(choice), stdin);

        switch (choice[0]) {
            case '1':
                encounter_socks(&sock_counter);
                break;
            case '2':
                printf("The Dancing Sock shows you some killer dance moves! You gain some rhythm but no socks.\n");
                break;
            case '3':
                printf("You try to knit a sock creature but accidentally create a monster! It's fluffy and friendly though!\n");
                break;
            case '4':
                printf("You have a grand total of %d socks, making you the King/Queen of Socks!\n", sock_counter);
                break;
            case '5':
                printf("You bravely decide to leave the Wacky Adventure. Until next time, %s!\n", name);
                exit(0);
            default:
                printf("Not sure what that means. Focus on socks, please!\n");
                break;
        }
    }
    
    return 0;
}