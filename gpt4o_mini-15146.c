//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void display_intro() {
    printf("Welcome to 'Romeo and Juliet: The Forbidden Love'\n");
    printf("You are Romeo, and your goal is to unite with Juliet.\n");
    printf("Choose wisely, as your choices will determine the fate of your love!\n\n");
}

void display_choices() {
    printf("Choose your action:\n");
    printf("1. Sneak out to meet Juliet\n");
    printf("2. Attend the party\n");
    printf("3. Go to the market\n");
    printf("4. Talk to Benvolio\n");
}

void sneak_out() {
    printf("You decided to sneak out to meet Juliet under the moonlight...\n");
    printf("You encounter Tybalt along the way!\n");
    printf("Choose your next action:\n");
    printf("1. Fight Tybalt\n");
    printf("2. Run away\n");
        
    int choice;
    scanf("%d", &choice);
    
    if (choice == 1) {
        printf("You have bravely fought Tybalt but ended up injuring him. Juliet is horrified.\n");
        printf("Love is lost! You lose!\n");
    } else if (choice == 2) {
        printf("You managed to escape and meet Juliet! A moment of pure bliss...\n");
        printf("You overcome obstacles, but can this love last?\n");
        success();
    } else {
        printf("Invalid choice. The moment slips away.\n");
    }
}

void attend_party() {
    printf("You decided to attend the party...\n");
    printf("You meet Juliet and dance under the stars!\n");
    printf("But it's getting late! Choose your action:\n");
    printf("1. Propose to Juliet\n");
    printf("2. Leave quietly\n");

    int choice;
    scanf("%d", &choice);

    if (choice == 1) {
        printf("Juliet is enamored by your proposal!\n");
        success();
    } else if (choice == 2) {
        printf("You leave without saying goodbye. Juliet is heartbroken.\n");
        printf("Love is lost! You lose!\n");
    } else {
        printf("Invalid choice. The moment slips away.\n");
    }
}

void go_to_market() {
    printf("You decide to go to the market...\n");
    printf("You find a beautiful gift for Juliet but run into the Capulet guards!\n");
    printf("Choose your action:\n");
    printf("1. Bribe the guards\n");
    printf("2. Run\n");

    int choice;
    scanf("%d", &choice);

    if (choice == 1) {
        printf("You successfully bribed the guards with gold!\n");
        printf("You gift the beautiful present to Juliet! She is enchanted by your gesture.\n");
        success();
    } else if (choice == 2) {
        printf("You fled but lost the gift! Juliet is disappointed.\n");
        printf("Love is lost! You lose!\n");
    } else {
        printf("Invalid choice. The moment slips away.\n");
    }
}

void talk_to_benvolio() {
    printf("You seek counsel from Benvolio...\n");
    printf("He gives you advice but warns of the dangers of your love.\n");
    printf("Choose your action:\n");
    printf("1. Ignore the warnings\n");
    printf("2. Take the advice seriously\n");

    int choice;
    scanf("%d", &choice);

    if (choice == 1) {
        printf("You choose to ignore his warnings and rush to Juliet.\n");
        success();
    } else if (choice == 2) {
        printf("You heed his advice and decide to take a step back.\n");
        printf("But in doing so, you lose the chance to meet Juliet. Love is lost! You lose!\n");
    } else {
        printf("Invalid choice. The moment slips away.\n");
    }
}

void success() {
    printf("Congratulations! You've found a moment of happiness with Juliet!\n");
    printf("But will your love survive the trials ahead?\n");
    printf("The story continues in the hearts of those who dare to love...\n");
    exit(0);
}

int main() {
    srand(time(NULL));  // Seed for random to add unpredictability

    display_intro();
    
    while (1) {
        display_choices();
        
        int action;
        printf("Enter your choice: ");
        scanf("%d", &action);
        
        switch (action) {
            case 1:
                sneak_out();
                break;
            case 2:
                attend_party();
                break;
            case 3:
                go_to_market();
                break;
            case 4:
                talk_to_benvolio();
                break;
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }
    }
    
    return 0;
}