//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <netinet/in.h>

#define MAX_PLAYERS 100
#define BUFFER_SIZE 256
#define PORT 8080

typedef struct {
    int sockfd;
    int player_id;
} Player;

Player players[MAX_PLAYERS];
int player_count = 0;

void *handle_client(void *arg);
void encrypt(char *message, int shift);
void decrypt(char *message, int shift);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int address_len = sizeof(address);

    // Creating socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Setting socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Binding socket to port
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening on the socket
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is running on port %d. Waiting for players...\n", PORT);

    while (1) {
        // Accept a new player
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&address_len)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        if (player_count >= MAX_PLAYERS) {
            const char *message = "Server full, you cannot join.\n";
            send(new_socket, message, strlen(message), 0);
            close(new_socket);
            continue;
        }

        players[player_count].sockfd = new_socket;
        players[player_count].player_id = player_count + 1;
        pthread_t thread;
        pthread_create(&thread, NULL, handle_client, (void *)&players[player_count]);
        player_count++;
    }

    return 0;
}

void *handle_client(void *arg) {
    Player player = *(Player*)arg;
    char buffer[BUFFER_SIZE];
    int valread;

    printf("Player %d connected.\n", player.player_id);
    char welcome_message[BUFFER_SIZE];
    snprintf(welcome_message, sizeof(welcome_message), "Welcome Player %d! Use 'msg <id> <shift> <message>' to send a message.\n", player.player_id);
    send(player.sockfd, welcome_message, strlen(welcome_message), 0);

    while ((valread = read(player.sockfd, buffer, sizeof(buffer))) > 0) {
        buffer[valread] = '\0';
        
        if (strncmp(buffer, "msg", 3) == 0) {
            int target_id;
            int shift;
            char message[BUFFER_SIZE];
            sscanf(buffer + 4, "%d %d %[^\n]", &target_id, &shift, message);

            if (target_id < 1 || target_id > player_count || target_id == player.player_id) {
                char response[] = "Invalid target player ID.\n";
                send(player.sockfd, response, strlen(response), 0);
                continue;
            }

            char encrypted_message[BUFFER_SIZE];
            strcpy(encrypted_message, message);
            encrypt(encrypted_message, shift);

            char target_message[BUFFER_SIZE];
            snprintf(target_message, sizeof(target_message), "From Player %d: %s\n", player.player_id, encrypted_message);
            send(players[target_id - 1].sockfd, target_message, strlen(target_message), 0);
        } else {
            char response[] = "Use 'msg <id> <shift> <message>' to send a message.\n";
            send(player.sockfd, response, strlen(response), 0);
        }
    }

    close(player.sockfd);
    printf("Player %d disconnected.\n", player.player_id);
    return NULL;
}

void encrypt(char *message, int shift) {
    for (int i = 0; message[i] != '\0'; ++i) {
        char c = message[i];

        if (c >= 'a' && c <= 'z') {
            message[i] = (c - 'a' + shift) % 26 + 'a';
        } else if (c >= 'A' && c <= 'Z') {
            message[i] = (c - 'A' + shift) % 26 + 'A';
        }
    }
}