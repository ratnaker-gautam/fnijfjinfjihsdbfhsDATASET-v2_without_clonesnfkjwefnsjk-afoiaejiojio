//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_PLAYERS 5
#define MAX_INPUT_SIZE 256

typedef struct {
    int player_id;
    char input[MAX_INPUT_SIZE];
    unsigned long checksum;
} Player;

Player players[MAX_PLAYERS];
int player_count = 0;
pthread_mutex_t lock;

unsigned long calculate_checksum(const char *input) {
    unsigned long checksum = 0;
    while (*input) {
        checksum += (unsigned char)(*input++);
    }
    return checksum;
}

void *player_thread(void *arg) {
    Player *player = (Player *)arg;
    pthread_mutex_lock(&lock);
    printf("Player %d, please enter a string: ", player->player_id);
    fgets(player->input, MAX_INPUT_SIZE, stdin);
    player->input[strcspn(player->input, "\n")] = 0; // Remove newline character
    player->checksum = calculate_checksum(player->input);
    printf("Player %d's input: \"%s\", Checksum: %lu\n", player->player_id, player->input, player->checksum);
    pthread_mutex_unlock(&lock);
    return NULL;
}

int main() {
    pthread_t threads[MAX_PLAYERS];
    pthread_mutex_init(&lock, NULL);
    
    while (player_count < MAX_PLAYERS) {
        Player *player = &players[player_count];
        player->player_id = player_count + 1;
        if (pthread_create(&threads[player_count], NULL, player_thread, player) != 0) {
            fprintf(stderr, "Error creating thread for player %d\n", player->player_id);
            return 1;
        }
        player_count++;

        char command[10];
        printf("Type 'exit' to stop adding players or any key to continue: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character
        if (strcmp(command, "exit") == 0) {
            break;
        }
    }

    for (int i = 0; i < player_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All players have finished. Final Checksum Results:\n");
    for (int i = 0; i < player_count; i++) {
        printf("Player %d: Input = \"%s\", Checksum = %lu\n", players[i].player_id, players[i].input, players[i].checksum);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}