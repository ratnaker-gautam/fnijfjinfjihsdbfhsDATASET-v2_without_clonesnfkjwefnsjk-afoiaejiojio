//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void start_game(void);
void play_game(void);
void end_game(int);

int main(void) {
    srand(time(NULL));

    printf("Welcome to the C Text-Based Adventure Game!\n");
    start_game();
    play_game();
    end_game(0);
    return 0;
}

void start_game(void) {
    printf("Your adventure begins in a dark forest. You can go north, south, east, or west.\n");
}

void play_game(void) {
    char direction[4];
    int choice;

    printf("Enter a direction: ");
    fgets(direction, 4, stdin);
    choice = atoi(direction);

    switch (choice) {
        case 1:
            printf("You have encountered a fierce beast! Do you fight or flee? (1 - fight, 2 - flee)\n");
            fgets(direction, 4, stdin);
            choice = atoi(direction);
            switch (choice) {
                case 1:
                    printf("You have bravely fought the beast and won!\n");
                    break;
                case 2:
                    printf("You have fled from the beast and escaped!\n");
                    break;
            }
            break;
        case 2:
            printf("You have stumbled upon a mysterious cave. Do you explore or retreat? (1 - explore, 2 - retreat)\n");
            fgets(direction, 4, stdin);
            choice = atoi(direction);
            switch (choice) {
                case 1:
                    printf("You have discovered a hidden treasure chest! You have won the game!\n");
                    end_game(1);
                    break;
                case 2:
                    printf("You have decided to retreat from the cave. You have lost the game.\n");
                    end_game(0);
                    break;
            }
            break;
        case 3:
            printf("You have fallen into a deep ravine. The game is over.\n");
            end_game(0);
            break;
        default:
            printf("Invalid input. Please try again.\n");
            play_game();
            break;
    }
}

void end_game(int outcome) {
    if (outcome == 1) {
        printf("Congratulations! You have won the game.\n");
    } else {
        printf("Game over. You have lost.\n");
    }
    printf("Press any key to exit.\n");
    getchar();
    exit(0);
}