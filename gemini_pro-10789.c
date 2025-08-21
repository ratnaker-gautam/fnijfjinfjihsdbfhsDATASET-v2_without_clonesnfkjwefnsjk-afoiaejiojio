//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_PLAYERS 4
#define MAX_ROOMS 10

typedef struct player {
    int fd;
    char name[32];
    int room;
    int score;
} player_t;

typedef struct room {
    int id;
    char name[32];
    int num_players;
    player_t players[MAX_PLAYERS];
} room_t;

room_t rooms[MAX_ROOMS];

void *player_thread(void *arg) {
    player_t *player = (player_t *)arg;
    char buffer[1024];

    while (1) {
        // Read data from the player
        int n = read(player->fd, buffer, sizeof(buffer));
        if (n <= 0) {
            // Player disconnected
            close(player->fd);
            free(player);
            return NULL;
        }

        // Process the data
        char *command = strtok(buffer, " ");
        if (strcmp(command, "join") == 0) {
            // Join a room
            char *room_name = strtok(NULL, " ");
            int room_id = -1;
            for (int i = 0; i < MAX_ROOMS; i++) {
                if (strcmp(rooms[i].name, room_name) == 0) {
                    room_id = i;
                    break;
                }
            }

            if (room_id == -1) {
                // Room not found
                write(player->fd, "Room not found\n", strlen("Room not found\n"));
            } else if (rooms[room_id].num_players >= MAX_PLAYERS) {
                // Room is full
                write(player->fd, "Room is full\n", strlen("Room is full\n"));
            } else {
                // Join the room
                rooms[room_id].players[rooms[room_id].num_players++] = *player;
                player->room = room_id;
                write(player->fd, "Joined room\n", strlen("Joined room\n"));
            }
        } else if (strcmp(command, "leave") == 0) {
            // Leave the room
            rooms[player->room].num_players--;
            player->room = -1;
            write(player->fd, "Left room\n", strlen("Left room\n"));
        } else if (strcmp(command, "list") == 0) {
            // List the rooms
            char buffer[1024];
            int n = 0;
            for (int i = 0; i < MAX_ROOMS; i++) {
                n += sprintf(buffer + n, "%d %s %d\n", rooms[i].id, rooms[i].name, rooms[i].num_players);
            }
            write(player->fd, buffer, n);
        } else if (strcmp(command, "chat") == 0) {
            // Send a chat message to the room
            char *message = strtok(NULL, "");
            for (int i = 0; i < rooms[player->room].num_players; i++) {
                if (rooms[player->room].players[i].fd != player->fd) {
                    write(rooms[player->room].players[i].fd, message, strlen(message));
                }
            }
        } else if (strcmp(command, "quit") == 0) {
            // Quit the game
            close(player->fd);
            free(player);
            return NULL;
        }
    }

    return NULL;
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    pthread_t thread;

    // Create the server socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        exit(1);
    }

    // Set the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(12345);

    // Bind the server socket to the address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for connections on the server socket
    if (listen(server_fd, MAX_PLAYERS) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept connections from clients
    while (1) {
        client_addr_len = sizeof(client_addr);
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_fd == -1) {
            perror("accept");
            continue;
        }

        // Create a new player thread
        player_t *player = malloc(sizeof(player_t));
        player->fd = client_fd;
        strcpy(player->name, inet_ntoa(client_addr.sin_addr));
        player->room = -1;
        player->score = 0;

        pthread_create(&thread, NULL, player_thread, player);
    }

    // Close the server socket
    close(server_fd);

    return 0;
}