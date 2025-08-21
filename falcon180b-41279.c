//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function prototypes
void start_game(void);
void play_game(void);
void end_game(int score);

// Global variables
int player_x, player_y;
int score;
char game_map[10][10];

int main(void) {
    srand(time(NULL));
    start_game();
    return 0;
}

// Initialize game
void start_game(void) {
    int i, j;

    // Initialize game map
    for(i = 0; i < 10; i++) {
        for(j = 0; j < 10; j++) {
            game_map[i][j] = rand() % 2;
        }
    }

    // Initialize player position
    player_x = 0;
    player_y = 0;

    // Print game map
    printf("\n");
    for(i = 0; i < 10; i++) {
        for(j = 0; j < 10; j++) {
            if(game_map[i][j] == 1) {
                printf("X ");
            } else {
                printf("_ ");
            }
        }
        printf("\n");
    }
}

// Play game
void play_game(void) {
    char input;

    while(1) {
        // Get player input
        printf("Enter your move (w/a/s/d): ");
        scanf("%c", &input);

        // Move player
        switch(input) {
            case 'w':
                if(player_y > 0 && game_map[player_y - 1][player_x] == 0) {
                    player_y--;
                }
                break;
            case 'a':
                if(player_x > 0 && game_map[player_y][player_x - 1] == 0) {
                    player_x--;
                }
                break;
            case's':
                if(player_y < 9 && game_map[player_y + 1][player_x] == 0) {
                    player_y++;
                }
                break;
            case 'd':
                if(player_x < 9 && game_map[player_y][player_x + 1] == 0) {
                    player_x++;
                }
                break;
            default:
                printf("Invalid move.\n");
        }

        // Check for game over
        if(player_x == 9 && player_y == 9) {
            end_game(100);
        } else if(game_map[player_y][player_x] == 1) {
            printf("You stepped on a landmine! Game over.\n");
            end_game(0);
        }
    }
}

// End game
void end_game(int score) {
    printf("\nGame over! Your score is %d.\n", score);
    exit(0);
}