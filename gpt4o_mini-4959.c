//GPT-4o-mini DATASET v1.0 Category: Compression algorithms ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYERS 5
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    int player_id;
    char message[MAX_MESSAGE_LENGTH];
    char compressed_message[MAX_MESSAGE_LENGTH];
} Player;

void compress_message(const char *input, char *output) {
    int count = 1;
    int i, j = 0;

    for (i = 0; input[i] != '\0'; i++) {
        if (input[i] == input[i + 1]) {
            count++;
        } else {
            j += sprintf(output + j, "%c%d", input[i], count);
            count = 1;
        }
    }
}

void display_player_messages(Player players[], int num_players) {
    printf("\nMessages sent by players:\n");
    for (int i = 0; i < num_players; i++) {
        printf("Player %d: %s\n", players[i].player_id, players[i].message);
        printf("Compressed: %s\n", players[i].compressed_message);
    }
}

int main() {
    Player players[MAX_PLAYERS];
    int num_players = 0;
    char input[MAX_MESSAGE_LENGTH];

    printf("Multiplayer Text Compression Game!\n");
    printf("Enter messages for players (type 'exit' to finish):\n");

    while (num_players < MAX_PLAYERS) {
        printf("Player %d, enter your message: ", num_players + 1);
        fgets(input, MAX_MESSAGE_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';  // remove newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        players[num_players].player_id = num_players + 1;
        strncpy(players[num_players].message, input, MAX_MESSAGE_LENGTH);
        
        compress_message(input, players[num_players].compressed_message);
        
        num_players++;
    }

    display_player_messages(players, num_players);
    
    return 0;
}