//GPT-4o-mini DATASET v1.0 Category: Table Game ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 20
#define NUM_PLAYERS 2

void print_board(int player_positions[]);
void roll_dice(int player_id, int player_positions[]);
void move_player(int player_id, int roll, int player_positions[]);
void check_for_special(int player_id, int *position);

int main() {
    int player_positions[NUM_PLAYERS] = {0, 0}; // Start at position 0
    int current_player = 0;

    printf("🎲 Welcome to Cheerful Dice Adventure! 🎲\n");

    while (1) {
        print_board(player_positions);
        roll_dice(current_player, player_positions);

        if (player_positions[current_player] >= BOARD_SIZE) {
            printf("🎉 Player %d wins! 🎉\n", current_player + 1);
            break;
        }

        // Switch players
        current_player = (current_player + 1) % NUM_PLAYERS;
    }

    printf("Thank you for playing! Goodbye! 🎈\n");
    return 0;
}

void print_board(int player_positions[]) {
    printf("\n🏰 Board Status: 🏰\n");
    for (int i = 0; i < BOARD_SIZE; i++) {
        int is_player = 0;
        for (int j = 0; j < NUM_PLAYERS; j++) {
            if (player_positions[j] == i) {
                printf(" P%d ", j + 1);
                is_player = 1;
            }
        }
        if (!is_player) {
            printf(" [] ");
        }
    }
    printf("\n");
}

void roll_dice(int player_id, int player_positions[]) {
    int roll = (rand() % 6) + 1; // Roll dice between 1 and 6
    printf("🎲 Player %d rolls a %d 🎲\n", player_id + 1, roll);
    move_player(player_id, roll, player_positions);
}

void move_player(int player_id, int roll, int player_positions[]) {
    player_positions[player_id] += roll;
    printf("Player %d moves to position %d.\n", player_id + 1, player_positions[player_id]);
    check_for_special(player_id, &player_positions[player_id]);
}

void check_for_special(int player_id, int *position) {
    if (*position == 7) {
        printf("✨ Player %d found a magic boost! Move ahead 2 extra spaces! ✨\n", player_id + 1);
        *position += 2; 
    } else if (*position == 15) {
        printf("🚧 Player %d hit a trap! Go back 3 spaces! 🚧\n", player_id + 1);
        *position -= 3;
    }

    // Ensure the player doesn't go below zero
    if (*position < 0) {
        *position = 0;
    }
}