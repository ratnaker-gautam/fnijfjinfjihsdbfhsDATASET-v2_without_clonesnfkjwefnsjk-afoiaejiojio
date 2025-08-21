//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_PLAYERS 10
#define MAX_NAME_LENGTH 20
#define MAX_MESSAGE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Player;

void init_player(Player *player) {
    strcpy(player->name, "Player");
    player->score = 0;
}

void print_player(Player player) {
    printf("%s: %d\n", player.name, player.score);
}

int main() {
    srand(time(NULL));
    
    char *names[MAX_PLAYERS] = {"Alice", "Bob", "Charlie", "Dave", "Eve", "Frank", "Grace", "Heidi", "Ivan", "Judy"};
    Player players[MAX_PLAYERS];
    
    int num_players = rand() % MAX_PLAYERS + 2; // Randomly choose number of players between 2 and 10
    
    for (int i = 0; i < num_players; i++) {
        int index = rand() % MAX_PLAYERS;
        strcpy(players[i].name, names[index]);
        players[i].score = 0;
    }
    
    char input[MAX_MESSAGE_LENGTH];
    while (1) {
        printf("Players:\n");
        for (int i = 0; i < num_players; i++) {
            print_player(players[i]);
        }
        
        printf("Enter your message: ");
        fgets(input, MAX_MESSAGE_LENGTH, stdin);
        
        char *message = input;
        while (*message!= '\n') {
            if (isalpha(*message)) {
                *message = toupper(*message);
            }
            message++;
        }
        
        for (int i = 0; i < num_players; i++) {
            if (strstr(input, players[i].name)) {
                players[i].score++;
            }
        }
    }
    
    return 0;
}