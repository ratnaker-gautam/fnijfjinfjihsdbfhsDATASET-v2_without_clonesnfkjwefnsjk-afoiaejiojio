//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CONNECTIONS 5

// Structure to store player data
typedef struct {
    int socket;
    char username[256];
    int score;
} Player;

// Structure to store database data
typedef struct {
    int id;
    char name[256];
    int score;
} DatabaseEntry;

// Array of players
Player players[MAX_CONNECTIONS];

// Array of database entries
DatabaseEntry database[100];

// Function to initialize the database
void init_database() {
    for (int i = 0; i < 100; i++) {
        database[i].id = i;
        sprintf(database[i].name, "Player %d", i);
        database[i].score = 0;
    }
}

// Function to handle a new player connection
void handle_new_connection(int socket) {
    // Read the player's username
    char username[256];
    read(socket, username, sizeof(username));

    // Add the player to the array of players
    int index = -1;
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (players[i].socket == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        // Too many players connected
        write(socket, "Too many players connected", strlen("Too many players connected"));
        close(socket);
        return;
    }

    players[index].socket = socket;
    strcpy(players[index].username, username);
    players[index].score = 0;

    // Send the player a welcome message
    char welcome_message[256];
    sprintf(welcome_message, "Welcome to the game, %s!", username);
    write(socket, welcome_message, strlen(welcome_message));
}

// Function to handle a player's request to get the database
void handle_get_database_request(int socket) {
    // Send the database to the player
    char database_string[10000];
    int database_string_length = 0;

    for (int i = 0; i < 100; i++) {
        char entry_string[256];
        sprintf(entry_string, "%d %s %d\n", database[i].id, database[i].name, database[i].score);
        strcat(database_string, entry_string);
        database_string_length += strlen(entry_string);
    }

    write(socket, database_string, database_string_length);
}

// Function to handle a player's request to update the database
void handle_update_database_request(int socket, char *update_string) {
    // Parse the update string
    int id, score;
    char name[256];
    sscanf(update_string, "%d %s %d", &id, name, &score);

    // Update the database
    database[id].score = score;

    // Send the updated database to all players
    char database_string[10000];
    int database_string_length = 0;

    for (int i = 0; i < 100; i++) {
        char entry_string[256];
        sprintf(entry_string, "%d %s %d\n", database[i].id, database[i].name, database[i].score);
        strcat(database_string, entry_string);
        database_string_length += strlen(entry_string);
    }

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (players[i].socket != 0) {
            write(players[i].socket, database_string, database_string_length);
        }
    }
}

// Main function
int main() {
    // Initialize the database
    init_database();

    // Create a socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return 1;
    }

    // Bind the socket to an address
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        return 1;
    }

    // Listen for connections
    if (listen(server_socket, MAX_CONNECTIONS) == -1) {
        perror("listen");
        return 1;
    }

    // Main loop
    while (1) {
        // Accept a new connection
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        // Handle the new connection in a separate thread
        pthread_t thread;
        pthread_create(&thread, NULL, handle_new_connection, (void *)client_socket);

        // Monitor the client sockets for activity
        fd_set read_fds;
        FD_ZERO(&read_fds);

        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            if (players[i].socket != 0) {
                FD_SET(players[i].socket, &read_fds);
            }
        }

        int activity = select(FD_SETSIZE, &read_fds, NULL, NULL, NULL);
        if (activity == -1) {
            perror("select");
            continue;
        }

        // Handle activity on the client sockets
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            if (players[i].socket != 0 && FD_ISSET(players[i].socket, &read_fds)) {
                // Read the request from the player
                char request[256];
                int request_length = read(players[i].socket, request, sizeof(request));

                if (request_length == -1) {
                    perror("read");
                    close(players[i].socket);
                    players[i].socket = 0;
                    continue;
                }

                // Handle the request
                if (strncmp(request, "get_database", strlen("get_database")) == 0) {
                    handle_get_database_request(players[i].socket);
                } else if (strncmp(request, "update_database", strlen("update_database")) == 0) {
                    handle_update_database_request(players[i].socket, request + strlen("update_database "));
                } else {
                    // Invalid request
                    char error_message[256];
                    sprintf(error_message, "Invalid request: %s", request);
                    write(players[i].socket, error_message, strlen(error_message));
                }
            }
        }
    }

    // Close the server socket
    close(server_socket);

    return 0;
}