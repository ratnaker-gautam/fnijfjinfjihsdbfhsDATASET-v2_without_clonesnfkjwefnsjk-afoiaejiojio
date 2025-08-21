//GPT-4o-mini DATASET v1.0 Category: QR code reader ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <zbar.h>

#define MAX_PLAYERS 5
#define QR_BUFFER_SIZE 256

typedef struct {
    int player_id;
    char qr_data[QR_BUFFER_SIZE];
} Player;

Player players[MAX_PLAYERS];
pthread_mutex_t lock;

void *reader_thread(void *arg) {
    Player *player = (Player *)arg;
    
    while (1) {
        printf("Player %d, enter QR code data (or 'exit' to quit): ", player->player_id);
        fgets(player->qr_data, QR_BUFFER_SIZE, stdin);
        player->qr_data[strcspn(player->qr_data, "\n")] = '\0'; // Remove newline

        if (strcmp(player->qr_data, "exit") == 0) {
            printf("Player %d exiting...\n", player->player_id);
            break;
        }

        pthread_mutex_lock(&lock);
        // Simulate QR code reading
        printf("Player %d is scanning ...\n", player->player_id);
        // Placeholder for QR code reading logic
        zbar_image_scanner_t *scanner = zbar_image_scanner_create();
        zbar_image_scanner_set_config(scanner, 0, ZBAR_CFG_ENABLE, 1);

        // In reality the code should decode the QR Code using image processing
        printf("Player %d scanned: %s\n", player->player_id, player->qr_data);

        // Clean up
        zbar_image_scanner_destroy(scanner);
        pthread_mutex_unlock(&lock);
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t players_thread[MAX_PLAYERS];
    pthread_mutex_init(&lock, NULL);

    printf("Welcome to the Multiplayer QR Code Reader!\n");
    for(int i = 0; i < MAX_PLAYERS; i++) {
        players[i].player_id = i + 1;
        if (pthread_create(&players_thread[i], NULL, reader_thread, (void *)&players[i]) != 0) {
            fprintf(stderr, "Error creating player thread %d\n", i);
            return 1;
        }
    }

    // Wait for all players to exit
    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(players_thread[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    printf("All players have exited. Thank you for playing!\n");
    return 0;
}