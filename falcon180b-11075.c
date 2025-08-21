//Falcon-180B DATASET v1.0 Category: Recursive ; Style: multiplayer
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>
#include<ctype.h>

#define MAX_PLAYERS 10
#define MAX_NAME_LENGTH 20
#define MAX_MESSAGE_LENGTH 100

typedef struct {
    int score;
    char name[MAX_NAME_LENGTH];
} Player;

void initialize_player(Player* player, char* name) {
    strcpy(player->name, name);
    player->score = 0;
}

int main() {
    int num_players;
    char input_buffer[MAX_MESSAGE_LENGTH];
    char player_names[MAX_PLAYERS][MAX_NAME_LENGTH];
    Player players[MAX_PLAYERS];
    int i;

    srand(time(NULL));
    num_players = rand() % MAX_PLAYERS + 2;

    printf("Welcome to the multiplayer game!\n");
    printf("There will be %d players.\n", num_players);

    for(i=0; i<num_players; i++) {
        printf("Enter player %d's name: ", i+1);
        fgets(input_buffer, MAX_MESSAGE_LENGTH, stdin);
        input_buffer[strcspn(input_buffer, "\n")] = '\0';
        strcpy(player_names[i], input_buffer);
        initialize_player(&players[i], player_names[i]);
    }

    while(1) {
        printf("Round %d\n", rand() % 1000 + 1);
        for(i=0; i<num_players; i++) {
            printf("Player %d's turn (%s).\n", i+1, players[i].name);
        }
        fgets(input_buffer, MAX_MESSAGE_LENGTH, stdin);
        input_buffer[strcspn(input_buffer, "\n")] = '\0';
        if(strcasecmp(input_buffer, "quit") == 0) {
            break;
        }
        else if(strcasecmp(input_buffer, "score") == 0) {
            printf("Scores:\n");
            for(i=0; i<num_players; i++) {
                printf("%s: %d\n", players[i].name, players[i].score);
            }
        }
        else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}