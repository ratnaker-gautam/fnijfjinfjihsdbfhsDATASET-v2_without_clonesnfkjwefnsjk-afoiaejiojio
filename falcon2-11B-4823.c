//Falcon2-11B DATASET v1.0 Category: Poker Game ; Style: careful
#include <stdio.h>
#include <stdlib.h>

// Define a card structure
typedef struct card {
    int rank;
    char suit;
} Card;

// Define a player structure
typedef struct player {
    char name[50];
    Card hand[5];
    int score;
} Player;

// Function to initialize a player
void initialize_player(Player *player, const char *name) {
    strcpy(player->name, name);
    for (int i = 0; i < 5; i++) {
        player->hand[i].rank = 0;
        player->hand[i].suit = 'c';
    }
    player->score = 0;
}

// Function to print a player's hand
void print_hand(Player *player) {
    printf("Player %s's hand:\n", player->name);
    for (int i = 0; i < 5; i++) {
        printf("Card %d: %c\n", i+1, player->hand[i].suit);
    }
}

// Function to simulate a game of poker
void poker_game(Player *players, int num_players) {
    // Deal 5 cards to each player
    for (int i = 0; i < num_players; i++) {
        printf("Dealing 5 cards to player %d:\n", i+1);
        for (int j = 0; j < 5; j++) {
            players[i].hand[j].rank = rand() % 13 + 1;
            players[i].hand[j].suit ='s' + j;
        }
    }
    
    // Calculate each player's score
    for (int i = 0; i < num_players; i++) {
        if (players[i].hand[0].rank == 14 || players[i].hand[1].rank == 14 ||
            players[i].hand[2].rank == 14 || players[i].hand[3].rank == 14 ||
            players[i].hand[4].rank == 14) {
            players[i].score = 5;
        } else if (players[i].hand[0].rank == 13 && players[i].hand[1].rank == 13 &&
                 players[i].hand[2].rank == 13) {
            players[i].score = 4;
        } else if (players[i].hand[0].rank == 13 && players[i].hand[1].rank == 13 &&
                 players[i].hand[2].rank == 12 && players[i].hand[3].rank == 12 &&
                 players[i].hand[4].rank == 12) {
            players[i].score = 3;
        } else if (players[i].hand[0].rank == 12 && players[i].hand[1].rank == 12 &&
                 players[i].hand[2].rank == 12 && players[i].hand[3].rank == 11 &&
                 players[i].hand[4].rank == 11) {
            players[i].score = 2;
        } else {
            players[i].score = 1;
        }
    }
    
    // Print the final scores
    printf("Final scores:\n");
    for (int i = 0; i < num_players; i++) {
        printf("Player %s: %d\n", players[i].name, players[i].score);
    }
}

int main() {
    // Create 2 players
    Player players[2];
    initialize_player(players, "Player 1");
    initialize_player(players+1, "Player 2");
    
    // Play the game
    poker_game(players, 2);
    
    return 0;
}