//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

int main() {
    srand(time(NULL));

    char name[20];
    printf("Welcome to the Adventure Game!\n");
    printf("What is your name? ");
    fgets(name, sizeof(name), stdin);
    printf("Hello %s, welcome to the game!\n", name);

    char choice[20];
    char destination[20];

    printf("You are standing in a forest, you can go to:\n");
    printf("1. Cave\n2. River\n3. Road\n");
    fgets(choice, sizeof(choice), stdin);

    switch(choice[0]) {
        case '1':
            printf("You enter the cave and find a treasure chest.\n");
            printf("What do you want to do?\n");
            printf("1. Open the chest\n2. Leave the cave\n");
            fgets(choice, sizeof(choice), stdin);

            switch(choice[0]) {
                case '1':
                    printf("You open the chest and find a golden apple.\n");
                    printf("Congratulations, you win the game!\n");
                    break;
                case '2':
                    printf("You leave the cave and continue your adventure.\n");
                    break;
                default:
                    printf("Invalid choice.\n");
            }
            break;
        case '2':
            printf("You hear a roar and a giant crocodile appears.\n");
            printf("What do you want to do?\n");
            printf("1. Run away\n2. Fight the crocodile\n");
            fgets(choice, sizeof(choice), stdin);

            switch(choice[0]) {
                case '1':
                    printf("You run away and find yourself back at the beginning of the game.\n");
                    break;
                case '2':
                    printf("You fight the crocodile and lose.\n");
                    printf("Game over.\n");
                    break;
                default:
                    printf("Invalid choice.\n");
            }
            break;
        case '3':
            printf("You walk down the road and find a castle.\n");
            printf("What do you want to do?\n");
            printf("1. Enter the castle\n2. Leave the road\n");
            fgets(choice, sizeof(choice), stdin);

            switch(choice[0]) {
                case '1':
                    printf("You enter the castle and find a princess.\n");
                    printf("What do you want to do?\n");
                    printf("1. Kiss the princess\n2. Leave the castle\n");
                    fgets(choice, sizeof(choice), stdin);

                    switch(choice[0]) {
                        case '1':
                            printf("You kiss the princess and win the game!\n");
                            break;
                        case '2':
                            printf("You leave the castle and continue your adventure.\n");
                            break;
                        default:
                            printf("Invalid choice.\n");
                    }
                    break;
                case '2':
                    printf("You leave the road and continue your adventure.\n");
                    break;
                default:
                    printf("Invalid choice.\n");
            }
            break;
        default:
            printf("Invalid choice.\n");
    }
}