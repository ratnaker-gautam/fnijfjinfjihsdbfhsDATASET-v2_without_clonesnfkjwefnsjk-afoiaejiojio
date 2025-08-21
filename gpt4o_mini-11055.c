//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_PLAYERS 5
#define BUFFER_SIZE 1024

typedef struct {
    char ip[16]; // to store the IPv4 address
    int player_id;
} Player;

void *ping_host(void *arg) {
    Player *player = (Player *)arg;
    char command[BUFFER_SIZE];

    // Prepare the ping command
    snprintf(command, sizeof(command), "ping -c 4 %s", player->ip);

    printf("Player %d is pinging: %s\n", player->player_id, player->ip);
    // Execute the ping command and print result
    FILE *ping_result = popen(command, "r");
    if (ping_result == NULL) {
        printf("Player %d could not ping %s\n", player->player_id, player->ip);
        return NULL;
    }

    char result[BUFFER_SIZE];
    while (fgets(result, sizeof(result), ping_result) != NULL) {
        printf("Player %d: %s", player->player_id, result);
    }

    pclose(ping_result);
    return NULL;
}

int main() {
    pthread_t threads[MAX_PLAYERS];
    Player players[MAX_PLAYERS];
    int player_count = 0;

    printf("Welcome to the Multiplayer Network Ping Test!\n");
    while (player_count < MAX_PLAYERS) {
        char ip[16];
        printf("Enter IP address for Player %d (or 'exit' to quit): ", player_count + 1);
        scanf("%15s", ip);

        if (strcmp(ip, "exit") == 0) {
            break;
        }

        // Validate IP address format
        struct sockaddr_in sa;
        int result = inet_pton(AF_INET, ip, &(sa.sin_addr));
        if (result == 0) {
            printf("Invalid IP address format. Please try again.\n");
            continue;
        }

        strncpy(players[player_count].ip, ip, sizeof(players[player_count].ip));
        players[player_count].player_id = player_count + 1;

        // Create a thread for pinging the host
        if (pthread_create(&threads[player_count], NULL, ping_host, (void *)&players[player_count]) != 0) {
            printf("Error creating thread for Player %d\n", player_count + 1);
            continue;
        }
        
        player_count++;
    }

    // Wait for all threads to finish
    for (int i = 0; i < player_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All players have finished pinging. Goodbye!\n");
    return 0;
}