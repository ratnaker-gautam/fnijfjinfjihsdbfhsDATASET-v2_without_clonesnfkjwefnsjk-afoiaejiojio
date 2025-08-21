//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main() {
    srand(time(NULL)); //seed random number generator

    int choice;
    char input[100];

    printf("Welcome to the Text-Based Adventure Game!\n");
    printf("You find yourself in a dark forest. There are four paths ahead of you:\n");
    printf("1. North\n");
    printf("2. South\n");
    printf("3. East\n");
    printf("4. West\n\n");

    while (1) {
        printf("Which path do you choose? ");
        fgets(input, sizeof(input), stdin); //get user input

        choice = atoi(input); //convert input to integer

        switch (choice) {
            case 1:
                printf("You have chosen the path to the north. You come across a river.\n");
                printf("1. Swim\n");
                printf("2. Build a raft\n\n");

                fgets(input, sizeof(input), stdin); //get user input

                choice = atoi(input); //convert input to integer

                switch (choice) {
                    case 1:
                        printf("You decide to swim across the river. As you reach the other side, you are ambushed by a pack of wolves.\n");
                        printf("Game Over\n");
                        break;
                    case 2:
                        printf("You decide to build a raft. You spend hours gathering wood and materials, but by the time you finish, it's nightfall.\n");
                        printf("You set up camp and spend the night. In the morning, you continue on your journey.\n");
                        break;
                }
                break;
            case 2:
                printf("You have chosen the path to the south. You come across a cave.\n");
                printf("1. Enter the cave\n");
                printf("2. Keep walking\n\n");

                fgets(input, sizeof(input), stdin); //get user input

                choice = atoi(input); //convert input to integer

                switch (choice) {
                    case 1:
                        printf("You decide to enter the cave. Inside, you find a treasure chest.\n");
                        printf("1. Open the chest\n");
                        printf("2. Leave the cave\n\n");

                        fgets(input, sizeof(input), stdin); //get user input

                        choice = atoi(input); //convert input to integer

                        switch (choice) {
                            case 1:
                                printf("You open the chest and find a map. You also find a note saying \"Beware of the giant spider in the west.\"\n");
                                printf("You add the map and note to your inventory.\n");
                                break;
                            case 2:
                                printf("You leave the cave without opening the chest. You continue on your journey.\n");
                                break;
                        }
                        break;
                    case 2:
                        printf("You keep walking. You eventually find your way back to the crossroads.\n");
                        break;
                }
                break;
            case 3:
                printf("You have chosen the path to the east. You come across a bridge.\n");
                printf("1. Cross the bridge\n");
                printf("2. Turn back\n\n");

                fgets(input, sizeof(input), stdin); //get user input

                choice = atoi(input); //convert input to integer

                switch (choice) {
                    case 1:
                        printf("You decide to cross the bridge. As you reach the other side, you are ambushed by a band of goblins.\n");
                        printf("Game Over\n");
                        break;
                    case 2:
                        printf("You decide to turn back. You eventually find your way back to the crossroads.\n");
                        break;
                }
                break;
            case 4:
                printf("You have chosen the path to the west. You come across a town.\n");
                printf("1. Enter the town\n");
                printf("2. Keep walking\n\n");

                fgets(input, sizeof(input), stdin); //get user input

                choice = atoi(input); //convert input to integer

                switch (choice) {
                    case 1:
                        printf("You decide to enter the town. Inside, you find a blacksmith who can upgrade your weapons.\n");
                        printf("1. Upgrade your weapons\n");
                        printf("2. Keep walking\n\n");

                        fgets(input, sizeof(input), stdin); //get user input

                        choice = atoi(input); //convert input to integer

                        switch (choice) {
                            case 1:
                                printf("You decide to upgrade your weapons. The blacksmith charges you a hefty fee, but your weapons become much stronger.\n");
                                break;
                            case 2:
                                printf("You keep walking. You eventually find your way back to the crossroads.\n");
                                break;
                        }
                        break;
                    case 2:
                        printf("You keep walking. You eventually find your way back to the crossroads.\n");
                        break;
                }
                break;
        }
    }
    return 0;
}