//Code Llama-13B DATASET v1.0 Category: Text processing ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 10
#define MAX_NAME_LEN 100

struct player {
    char name[MAX_NAME_LEN];
    int score;
};

int main() {
    struct player players[MAX_PLAYERS];
    int num_players = 0;
    char command[100];

    while (num_players < MAX_PLAYERS) {
        printf("Enter player name: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;
        strcpy(players[num_players].name, command);
        players[num_players].score = 0;
        num_players++;
    }

    while (1) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;
        if (strcmp(command, "quit") == 0) {
            break;
        } else if (strcmp(command, "score") == 0) {
            printf("Score: %d\n", players[0].score);
        } else if (strcmp(command, "add") == 0) {
            printf("Enter player name and score: ");
            fgets(command, sizeof(command), stdin);
            command[strcspn(command, "\n")] = 0;
            char* name = strtok(command, " ");
            char* score = strtok(NULL, " ");
            int player_index = -1;
            for (int i = 0; i < num_players; i++) {
                if (strcmp(players[i].name, name) == 0) {
                    player_index = i;
                    break;
                }
            }
            if (player_index != -1) {
                players[player_index].score += atoi(score);
            }
        } else {
            printf("Invalid command\n");
        }
    }

    printf("Final score: %d\n", players[0].score);

    return 0;
}