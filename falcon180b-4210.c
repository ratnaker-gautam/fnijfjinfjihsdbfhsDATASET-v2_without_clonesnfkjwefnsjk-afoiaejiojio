//Falcon-180B DATASET v1.0 Category: Cryptographic hash function ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <openssl/sha.h>

#define MAX_PLAYERS 10
#define MAX_PASSWORD_LENGTH 32

typedef struct {
    char username[16];
    char password[MAX_PASSWORD_LENGTH + 1];
    unsigned char hash[SHA256_DIGEST_LENGTH];
} Player;

void init_player(Player *player, const char *username, const char *password) {
    strncpy(player->username, username, sizeof(player->username));
    strncpy(player->password, password, sizeof(player->password));
    SHA256(player->password, strlen(player->password), player->hash);
}

int main() {
    srand(time(NULL));

    Player players[MAX_PLAYERS];
    int num_players = 0;

    while (num_players < MAX_PLAYERS) {
        char username[16];
        sprintf(username, "Player%d", num_players + 1);

        while (1) {
            printf("Enter a username: ");
            scanf("%15s", username);

            if (strlen(username) == 0) {
                printf("Username cannot be empty.\n");
                continue;
            }

            for (int i = 0; i < num_players; i++) {
                if (strcmp(players[i].username, username) == 0) {
                    printf("Username already taken.\n");
                    break;
                }
            }

            break;
        }

        char password[MAX_PASSWORD_LENGTH + 1];
        printf("Enter a password: ");
        scanf("%32s", password);

        init_player(&players[num_players], username, password);
        num_players++;
    }

    int server_player_index = rand() % num_players;
    Player *server_player = &players[server_player_index];

    printf("Server player: %s\n", server_player->username);
    for (int i = 0; i < num_players; i++) {
        if (i == server_player_index)
            continue;

        printf("Player %d: %s\n", i + 1, players[i].username);
    }

    return 0;
}