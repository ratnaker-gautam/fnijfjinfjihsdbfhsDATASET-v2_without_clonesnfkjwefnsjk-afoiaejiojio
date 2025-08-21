//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GARDEN_SIZE 5
#define MAX_FLOWERS 10

char garden[GARDEN_SIZE][GARDEN_SIZE];
int flowers_collected = 0;

void initialize_garden() {
    for (int i = 0; i < GARDEN_SIZE; i++)
        for (int j = 0; j < GARDEN_SIZE; j++)
            garden[i][j] = '.';

    // Randomly place flowers in the garden
    srand(time(0));
    for (int i = 0; i < MAX_FLOWERS; i++) {
        int x, y;
        do {
            x = rand() % GARDEN_SIZE;
            y = rand() % GARDEN_SIZE;
        } while (garden[x][y] != '.');
        garden[x][y] = 'F';
    }

    // Place animals
    int animal_count = 3;
    for (int i = 0; i < animal_count; i++) {
        int x, y;
        do {
            x = rand() % GARDEN_SIZE;
            y = rand() % GARDEN_SIZE;
        } while (garden[x][y] != '.');
        garden[x][y] = 'A'; // 'A' for Animal
    }
}

void display_garden(int player_x, int player_y) {
    printf("\nYour current position is (%d, %d)\n", player_x, player_y);
    printf("Flowers collected: %d\n", flowers_collected);
    printf("Garden layout:\n");
    
    for (int i = 0; i < GARDEN_SIZE; i++) {
        for (int j = 0; j < GARDEN_SIZE; j++) {
            if (i == player_x && j == player_y) {
                printf("P ");  // Player's position
            } else {
                printf("%c ", garden[i][j]);
            }
        }
        printf("\n");
    }
}

int main() {
    int player_x = 0, player_y = 0;
    char move;

    initialize_garden();

    while (1) {
        display_garden(player_x, player_y);
        printf("Move (w/a/s/d to move up/left/down/right, q to quit): ");
        scanf(" %c", &move);

        if (move == 'q') {
            printf("Thank you for exploring the garden! You collected %d flowers.\n", flowers_collected);
            break;
        }

        int new_x = player_x, new_y = player_y;

        if (move == 'w' && player_x > 0) new_x--;
        else if (move == 's' && player_x < GARDEN_SIZE - 1) new_x++;
        else if (move == 'a' && player_y > 0) new_y--;
        else if (move == 'd' && player_y < GARDEN_SIZE - 1) new_y++;

        if (new_x != player_x || new_y != player_y) {
            player_x = new_x;
            player_y = new_y;

            if (garden[player_x][player_y] == 'F') {
                printf("You found a flower! 🌸\n");
                flowers_collected++;
                garden[player_x][player_y] = '.'; // Remove flower
            } else if (garden[player_x][player_y] == 'A') {
                printf("You encountered a friendly animal! 🐶\n");
                // Just display a friendly message
            } else {
                printf("Just more peaceful garden scenery.\n");
            }
        }
    }

    return 0;
}