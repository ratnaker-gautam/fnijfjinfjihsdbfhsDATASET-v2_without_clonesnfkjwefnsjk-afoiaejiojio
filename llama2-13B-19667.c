//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_MAX_LENGTH 20
#define PLAYERS_MAX_NUMBER 4

// Structure to store player information
typedef struct {
    char name[20];
    char password[PASSWORD_MAX_LENGTH];
} player_t;

// Array to store all players
player_t players[PLAYERS_MAX_NUMBER];

// Function to generate a random password
void generate_password(char *password) {
    int i, j;
    for (i = 0; i < PASSWORD_MAX_LENGTH; i++) {
        password[i] = 'a' + (rand() % 26);
    }
}

// Function to compare two passwords
int compare_passwords(const char *password1, const char *password2) {
    int i, j;
    for (i = 0; i < PASSWORD_MAX_LENGTH; i++) {
        if (password1[i] != password2[i]) {
            return 0;
        }
    }
    return 1;
}

// Function to add a new player
void add_player(char *name, char *password) {
    int i;
    for (i = 0; i < PLAYERS_MAX_NUMBER; i++) {
        if (strcmp(players[i].name, name) == 0) {
            break;
        }
    }
    if (i == PLAYERS_MAX_NUMBER) {
        printf("Player %s already exists.\n", name);
        return;
    }
    strcpy(players[i].name, name);
    generate_password(players[i].password);
}

// Function to remove a player
void remove_player(char *name) {
    int i;
    for (i = 0; i < PLAYERS_MAX_NUMBER; i++) {
        if (strcmp(players[i].name, name) == 0) {
            break;
        }
    }
    if (i == PLAYERS_MAX_NUMBER) {
        printf("Player %s does not exist.\n", name);
        return;
    }
    memset(players[i].name, 0, 20);
    memset(players[i].password, 0, 20);
}

// Function to display all players
void display_players() {
    int i;
    for (i = 0; i < PLAYERS_MAX_NUMBER; i++) {
        printf("%d. %s (%s)\n", i + 1, players[i].name, players[i].password);
    }
}

int main() {
    // Initialize players
    for (int i = 0; i < PLAYERS_MAX_NUMBER; i++) {
        players[i].name[0] = 0;
        players[i].password[0] = 0;
    }

    // Add players
    add_player("Alice", "alice");
    add_player("Bob", "bob");
    add_player("Charlie", "charlie");

    // Remove players
    remove_player("Alice");
    remove_player("Bob");

    // Display players
    display_players();

    return 0;
}