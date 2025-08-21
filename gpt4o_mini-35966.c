//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_PLAYERS 5
#define BUFFER_SIZE 256

typedef struct {
    int sockfd;
    char username[30];
} Player;

Player* players[MAX_PLAYERS];
int player_count = 0;
pthread_mutex_t player_mutex;

void* handle_player(void* arg) {
    Player* player = (Player*)arg;
    char buffer[BUFFER_SIZE];

    while (1) {
        int bytes_received = recv(player->sockfd, buffer, sizeof(buffer), 0);
        if (bytes_received < 0) {
            perror("Error receiving data");
            break;
        }
        buffer[bytes_received] = '\0';

        printf("[%s]: %s\n", player->username, buffer);

        // Broadcast message to other players
        pthread_mutex_lock(&player_mutex);
        for (int i = 0; i < player_count; i++) {
            if (players[i]->sockfd != player->sockfd) {
                send(players[i]->sockfd, buffer, bytes_received, 0);
            }
        }
        pthread_mutex_unlock(&player_mutex);
    }

    // Cleanup when player leaves
    close(player->sockfd);
    pthread_mutex_lock(&player_mutex);
    printf("%s has left the room.\n", player->username);
    for (int i = 0; i < player_count; i++) {
        if (players[i] == player) {
            players[i] = players[--player_count];
            break;
        }
    }
    pthread_mutex_unlock(&player_mutex);
    free(player);
    return NULL;
}

int main(int argc, char** argv) {
    int server_sockfd, new_sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    pthread_t thread_id;

    if (pthread_mutex_init(&player_mutex, NULL) != 0) {
        perror("Mutex initialization failed");
        exit(EXIT_FAILURE);
    }

    if ((server_sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        close(server_sockfd);
        exit(EXIT_FAILURE);
    }

    if (listen(server_sockfd, MAX_PLAYERS) < 0) {
        perror("Listening failed");
        close(server_sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Server is running and waiting for players...\n");

    while (player_count < MAX_PLAYERS) {
        new_sockfd = accept(server_sockfd, (struct sockaddr*)&client_addr, &client_len);
        if (new_sockfd < 0) {
            perror("Accepting connection failed");
            continue; // Skip this loop iteration on error
        }

        Player* new_player = (Player*)malloc(sizeof(Player));
        if (!new_player) {
            perror("Memory allocation failed");
            close(new_sockfd);
            continue; // Skip this loop iteration on error
        }

        printf("A new player has connected. Enter your username: ");
        read(new_sockfd, new_player->username, sizeof(new_player->username));
        new_player->username[strcspn(new_player->username, "\n")] = '\0'; // Remove newline

        pthread_mutex_lock(&player_mutex);
        players[player_count++] = new_player;
        printf("Player %s joined the room.\n", new_player->username);
        pthread_mutex_unlock(&player_mutex);

        // Start a thread to handle the player's communication
        if (pthread_create(&thread_id, NULL, handle_player, new_player) != 0) {
            perror("Failed to create thread");
            close(new_sockfd);
            return EXIT_FAILURE;
        }
        pthread_detach(thread_id); // Let the thread clean up after itself
    }

    // If the server reaches maximum players, close the server socket
    close(server_sockfd);
    pthread_mutex_destroy(&player_mutex);
    return EXIT_SUCCESS;
}