//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 4
#define MAX_EXPENSES 100

// Player struct
typedef struct {
    char name[20];
    int expenses[MAX_EXPENSES];
    int num_expenses;
} Player;

// Game state struct
typedef struct {
    Player players[MAX_PLAYERS];
    int num_players;
    int current_player;
} GameState;

// Function to add a player to the game
void add_player(GameState *game_state, char *name) {
    strcpy(game_state->players[game_state->num_players].name, name);
    game_state->players[game_state->num_players].num_expenses = 0;
    game_state->num_players++;
}

// Function to add an expense to a player
void add_expense(GameState *game_state, char *player_name, int amount) {
    int i;
    for (i = 0; i < game_state->num_players; i++) {
        if (strcmp(game_state->players[i].name, player_name) == 0) {
            game_state->players[i].expenses[game_state->players[i].num_expenses] = amount;
            game_state->players[i].num_expenses++;
            break;
        }
    }
}

// Function to calculate the total expenses for a player
int calculate_total_expenses(GameState *game_state, char *player_name) {
    int i;
    int total = 0;
    for (i = 0; i < game_state->num_players; i++) {
        if (strcmp(game_state->players[i].name, player_name) == 0) {
            for (int j = 0; j < game_state->players[i].num_expenses; j++) {
                total += game_state->players[i].expenses[j];
            }
            break;
        }
    }
    return total;
}

// Function to print the game state
void print_game_state(GameState *game_state) {
    int i, j;
    for (i = 0; i < game_state->num_players; i++) {
        printf("%s\n", game_state->players[i].name);
        for (j = 0; j < game_state->players[i].num_expenses; j++) {
            printf(" - %d\n", game_state->players[i].expenses[j]);
        }
        printf("\n");
    }
}

// Main game loop
int main() {
    // Initialize game state
    GameState game_state;
    game_state.num_players = 0;
    game_state.current_player = 0;

    // Add players to the game
    add_player(&game_state, "Alice");
    add_player(&game_state, "Bob");
    add_player(&game_state, "Carol");
    add_player(&game_state, "Dave");

    // Add expenses to the players
    add_expense(&game_state, "Alice", 10);
    add_expense(&game_state, "Alice", 20);
    add_expense(&game_state, "Bob", 30);
    add_expense(&game_state, "Bob", 40);
    add_expense(&game_state, "Carol", 50);
    add_expense(&game_state, "Carol", 60);
    add_expense(&game_state, "Dave", 70);
    add_expense(&game_state, "Dave", 80);

    // Print the game state
    print_game_state(&game_state);

    // Calculate the total expenses for each player
    int alice_total = calculate_total_expenses(&game_state, "Alice");
    int bob_total = calculate_total_expenses(&game_state, "Bob");
    int carol_total = calculate_total_expenses(&game_state, "Carol");
    int dave_total = calculate_total_expenses(&game_state, "Dave");

    // Print the total expenses for each player
    printf("Alice's total expenses: %d\n", alice_total);
    printf("Bob's total expenses: %d\n", bob_total);
    printf("Carol's total expenses: %d\n", carol_total);
    printf("Dave's total expenses: %d\n", dave_total);

    return 0;
}