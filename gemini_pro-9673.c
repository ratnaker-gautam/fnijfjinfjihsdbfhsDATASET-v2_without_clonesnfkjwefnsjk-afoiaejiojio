//GEMINI-pro DATASET v1.0 Category: Educational ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A wild C program appears!

// Let's roll some dice for fun
#define DICE_SIDES 6
int roll_dice(void) {
    return rand() % DICE_SIDES + 1;
}

// The main function where all the magic happens
// (Get ready for a wild ride!)
int main(void) {
    // Set up a nice random seed for our dice adventures
    srand(time(NULL));

    // Now, let's introduce our cast of characters
    char *characters[] = {
        "The Brave Adventurer",
        "The Sneaky Rogue",
        "The Wise Wizard",
        "The Mighty Barbarian",
        "The Dazzling Bard",
    };

    // Each character has a corresponding dice roll to determine their fate
    int rolls[] = {0, 0, 0, 0, 0};

    // Let's get the party started!
    printf("Welcome to the Dicey Dungeons of Destiny!\n");
    printf("Each character will roll a die to determine their fate.\n");
    for (int i = 0; i < 5; i++) {
        printf("%s rolls:\n", characters[i]);
        rolls[i] = roll_dice();
        printf("... %d!\n", rolls[i]);
    }

    // Time to unveil the thrilling results!
    printf("\nAnd the destiny of our characters is revealed...\n");
    for (int i = 0; i < 5; i++) {
        switch (rolls[i]) {
        case 1:
            printf("%s has stumbled into a deep pit of despair.\n", characters[i]);
            break;
        case 2:
            printf("%s has found a magical sword and is ready for adventure!\n", characters[i]);
            break;
        case 3:
            printf("%s has befriended a mischievous goblin sidekick.\n", characters[i]);
            break;
        case 4:
            printf("%s has lost all their belongings and is now penniless.\n", characters[i]);
            break;
        case 5:
            printf("%s has discovered a hidden treasure and is now filthy rich!\n", characters[i]);
            break;
        case 6:
            printf("%s has been transformed into a talking frog and is hopping mad about it.\n", characters[i]);
            break;
        }
    }

    // And so, our brave adventurers set off on their destiny-filled journey,
    // each with their own unique and hilarious fate in store.
    printf("May the dice be ever in their favor!\n");
    printf("Go forth, brave adventurers, and may your dice rolls be gloriously absurd!\n");

    return 0;
}