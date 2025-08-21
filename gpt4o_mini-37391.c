//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLAYERS 2
#define MAX_ROUNDS 5
#define INPUT_LENGTH 50

typedef struct {
    char name[30];
    int score;
} Player;

void welcome_message() {
    printf("********************************************\n");
    printf("*        Welcome to the Magical Quest!    *\n");
    printf("* You will embark on an adventure of skill *\n");
    printf("*  and luck against the mystical creatures! *\n");
    printf("********************************************\n");
}

void get_player_names(Player players[MAX_PLAYERS]) {
    for(int i = 0; i < MAX_PLAYERS; i++) {
        printf("Enter name for Player %d: ", i + 1);
        fgets(players[i].name, sizeof(players[i].name), stdin);
        players[i].name[strcspn(players[i].name, "\n")] = 0; // Remove newline character
        players[i].score = 0;
    }
}

void display_scores(Player players[MAX_PLAYERS]) {
    printf("\nCurrent Scores:\n");
    for(int i = 0; i < MAX_PLAYERS; i++) {
        printf("%s: %d\n", players[i].name, players[i].score);
    }
    printf("\n");
}

int play_round(Player players[MAX_PLAYERS], int round) {
    printf("Round %d starts now!\n", round);
    int winner = rand() % MAX_PLAYERS;
    printf("%s faces a mystical creature!\n", players[winner].name);

    int outcome = rand() % 100; // Random outcome
    if (outcome < 50) {
        printf("Alas! %s was defeated!\n", players[winner].name);
        return (winner + 1) % MAX_PLAYERS; // The other player wins
    }
    
    printf("Victory! %s defeated the creature!\n", players[winner].name);
    return winner; // The current player wins
}

int main() {
    srand(time(NULL));
    Player players[MAX_PLAYERS];

    welcome_message();
    get_player_names(players);
    
    for(int round = 1; round <= MAX_ROUNDS; round++) {
        int winner = play_round(players, round);
        players[winner].score += 10; // Winner gains points
        display_scores(players);
    }
    
    // Determine the overall winner
    if (players[0].score > players[1].score) {
        printf("Congratulations! %s is the champion of the Magical Quest with %d points!\n", players[0].name, players[0].score);
    } else if (players[0].score < players[1].score) {
        printf("Congratulations! %s is the champion of the Magical Quest with %d points!\n", players[1].name, players[1].score);
    } else {
        printf("It's a tie! Both players scored %d points!\n", players[0].score);
    }

    printf("Thank you for playing!\n");
    return 0;
}