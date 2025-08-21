//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdint.h>

#define MAX_PLAYERS 4
#define MAX_NAME_LEN 32
#define MAX_MESSAGE_LEN 256
#define PACKET_SIZE 1024

typedef struct {
    char name[MAX_NAME_LEN];
    uint32_t checksum;
} Player;

void init_player(Player *player) {
    strcpy(player->name, "Player ");
    player->checksum = rand();
}

void print_player(Player *player) {
    printf("Name: %s\nChecksum: %u\n", player->name, player->checksum);
}

uint32_t calc_checksum(const char *message, size_t length) {
    uint32_t checksum = 0;
    for (size_t i = 0; i < length; ++i) {
        checksum += message[i];
    }
    return checksum;
}

int main() {
    srand(time(NULL));

    Player players[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        init_player(&players[i]);
    }

    char message[MAX_MESSAGE_LEN];
    size_t message_length = 0;

    while (1) {
        printf("Enter message (max %d characters): ", MAX_MESSAGE_LEN - 1);
        fgets(message, sizeof(message), stdin);
        message_length = strlen(message);

        if (message_length > MAX_MESSAGE_LEN - 1) {
            printf("Message too long.\n");
            continue;
        }

        uint32_t checksum = calc_checksum(message, message_length);

        printf("Message: %s\nChecksum: %u\n", message, checksum);

        for (int i = 0; i < MAX_PLAYERS; ++i) {
            Player *player = &players[i];
            if (player->checksum == checksum) {
                printf("Player %d wins!\n", i + 1);
                break;
            }
        }
    }

    return 0;
}