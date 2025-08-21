//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <time.h>

#define MAX_PLAYERS 5
#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

typedef struct {
    int player_id;
    char server_ip[16];
} Player;

Player players[MAX_PLAYERS];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *ping_server(void *arg) {
    Player *player = (Player *)arg;
    int sock_fd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    struct timespec start, end;
    long duration;

    sock_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock_fd < 0) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, player->server_ip, &server_addr.sin_addr);

    while (1) {
        clock_gettime(CLOCK_MONOTONIC, &start);
        
        // Send ping
        snprintf(buffer, sizeof(buffer), "PING from player %d", player->player_id);
        sendto(sock_fd, buffer, strlen(buffer), 0, (struct sockaddr*)&server_addr, sizeof(server_addr));
        
        // Receive response
        int len = recvfrom(sock_fd, buffer, BUFFER_SIZE, 0, NULL, NULL);
        if (len < 0) {
            perror("Failed to receive a response");
        } else {
            buffer[len] = '\0'; // Null terminate the received message
            clock_gettime(CLOCK_MONOTONIC, &end);
            duration = (end.tv_sec - start.tv_sec) * 1000 + (end.tv_nsec - start.tv_nsec) / 1000000;
            pthread_mutex_lock(&mutex);
            printf("Player %d received: %s | Latency: %ld ms\n", player->player_id, buffer, duration);
            pthread_mutex_unlock(&mutex);
        }

        sleep(1); // Wait for 1 second before the next ping
    }

    close(sock_fd);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[MAX_PLAYERS];
    
    char server_ip[16];
    printf("Enter the server IP address to ping: ");
    scanf("%15s", server_ip);

    for (int i = 0; i < MAX_PLAYERS; i++) {
        players[i].player_id = i + 1;
        strncpy(players[i].server_ip, server_ip, sizeof(players[i].server_ip));
        
        if (pthread_create(&threads[i], NULL, ping_server, (void *)&players[i]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}