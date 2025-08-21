//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void intro() {
    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("You are a brave adventurer on a quest to find the lost treasure.\n");
    printf("Along the way, you will face many challenges and obstacles.\n");
    printf("Are you ready to begin your journey? (y/n)\n");
    char choice;
    scanf("%c", &choice);
    if (choice == 'y' || choice == 'Y') {
        game();
    } else {
        printf("Thanks for playing! Goodbye.\n");
        exit(0);
    }
}

void game() {
    int health = 100;
    int treasure = 0;
    int room = 1;
    char choice;

    while (health > 0 && treasure == 0) {
        system("clear");
        printf("You are in room %d.\n", room);
        printf("Your health is %d.\n", health);
        printf("You have found %d treasures.\n", treasure);
        printf("What would you like to do?\n");
        printf("1. Search for treasure\n");
        printf("2. Rest\n");
        printf("3. Quit\n");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                if (treasure == 0) {
                    printf("You search the room and find a treasure!\n");
                    treasure = 1;
                } else {
                    printf("You have already found the treasure in this room.\n");
                }
                break;
            case '2':
                printf("You rest and regain some health.\n");
                health += 10;
                break;
            case '3':
                printf("Thanks for playing! Goodbye.\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }

        if (health <= 0) {
            printf("You have died. Game over.\n");
            exit(0);
        }

        if (treasure == 1) {
            printf("Congratulations! You have found all the treasures.\n");
            exit(0);
        }

        room++;
    }
}

int main() {
    srand(time(NULL));
    intro();
    return 0;
}