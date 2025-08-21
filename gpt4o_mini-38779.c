//GPT-4o-mini DATASET v1.0 Category: Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CMD_LEN 100

void introduction() {
    printf("Welcome to the Spooky Forest Adventure!\n");
    printf("In this game, you will navigate through a haunted forest\n");
    printf("and make choices that will determine your fate.\n");
    printf("Good luck!\n\n");
}

void encounterGhost() {
    printf("You look around and see a ghost floating nearby!\n");
    printf("Do you want to (1) Run away or (2) Talk to the ghost? ");
}

void followPath() {
    printf("You follow a narrow path and come across a mysterious old cabin.\n");
    printf("Do you want to (1) Enter the cabin or (2) Keep walking? ");
}

void treasureFound() {
    printf("You found a treasure chest! Do you want to (1) Open it or (2) Leave it? ");
}

void gameOver() {
    printf("You have reached the end of your adventure. Game Over!\n");
    exit(0);
}

void runGame() {
    char command[MAX_CMD_LEN];
    int choice;

    introduction();

    while (1) {
        printf("You are standing at the entrance of the spooky forest.\n");
        printf("Do you want to (1) Enter the forest or (2) Run away? ");
        fgets(command, MAX_CMD_LEN, stdin);
        choice = atoi(command);

        if (choice == 1) {
            printf("As you enter the forest, the trees shake ominously.\n");
            encounterGhost();
            fgets(command, MAX_CMD_LEN, stdin);
            choice = atoi(command);

            if (choice == 1) {
                printf("You run away screaming and escape the forest safely! Well done!\n");
                gameOver();
            } else {
                printf("You decided to talk to the ghost.\n");
                printf("The ghost tells you about a hidden treasure in the forest.\n");
                followPath();

                fgets(command, MAX_CMD_LEN, stdin);
                choice = atoi(command);

                if (choice == 1) {
                    printf("You enter the cabin.\n");
                    treasureFound();

                    fgets(command, MAX_CMD_LEN, stdin);
                    choice = atoi(command);
                    if (choice == 1) {
                        printf("You open the chest and find gold coins! You are rich!\n");
                    } else {
                        printf("You leave the chest closed. Maybe another time...\n");
                    }
                    gameOver();
                } else {
                    printf("You keep walking and find yourself lost in the forest.\n");
                    printf("Suddenly, a wild bear appears and chases you out! Yikes!\n");
                    gameOver();
                }
            }
        } else {
            printf("You run away from the forest and return home. Safe and sound!\n");
            gameOver();
        }
    }
}

int main() {
    runGame();
    return 0;
}