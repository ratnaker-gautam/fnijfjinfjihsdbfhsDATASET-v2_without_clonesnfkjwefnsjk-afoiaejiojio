//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int rand_num(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

// Function to print a message with a delay
void delay_print(char* message) {
    for (int i = 0; message[i]!= '\0'; i++) {
        printf("%c", message[i]);
        fflush(stdout);
        usleep(200000); // 200ms delay
    }
}

// Function to play the game
void play_game() {
    int player_health = 100;
    int enemy_health = rand_num(50, 100);

    printf("You are a space adventurer on a mission to defeat the evil alien overlord!\n");
    printf("The overlord has %d health points.\n", enemy_health);

    while (player_health > 0 && enemy_health > 0) {
        int player_attack = rand_num(1, 10);
        int enemy_attack = rand_num(1, 10);

        printf("Round %d:\n", rand_num(1, 10));
        printf("You attack with %d points of damage!\n", player_attack);
        enemy_health -= player_attack;

        if (enemy_health <= 0) {
            printf("You have defeated the evil alien overlord!\n");
            break;
        }

        printf("The overlord attacks with %d points of damage!\n", enemy_attack);
        player_health -= enemy_attack;

        if (player_health <= 0) {
            printf("You have been defeated by the evil alien overlord.\n");
            break;
        }

        delay_print("Press enter to continue...\n");
    }

    if (player_health > 0) {
        printf("Congratulations! You have won the game!\n");
    } else {
        printf("Game over. Thanks for playing!\n");
    }
}

int main() {
    srand(time(NULL));
    play_game();
    return 0;
}