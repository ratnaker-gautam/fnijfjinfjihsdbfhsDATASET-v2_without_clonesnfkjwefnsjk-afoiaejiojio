//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

// Define the maximum number of players
#define MAX_PLAYERS 10

// Define the maximum size of a message
#define MAX_MESSAGE_SIZE 1024

// Define the port number to listen on
#define PORT 8080

// Define the semaphore to protect the player list
sem_t player_list_lock;

// Define the player list
struct player {
    int socket;
    char name[MAX_MESSAGE_SIZE];
    char message[MAX_MESSAGE_SIZE];
    time_t last_active;
};

struct player player_list[MAX_PLAYERS];

// Define the thread function
void *player_thread(void *arg) {
    int socket = (int)arg;
    char buffer[MAX_MESSAGE_SIZE];
    int bytes_received;

    // Receive the player's name
    bytes_received = recv(socket, buffer, MAX_MESSAGE_SIZE, 0);
    if (bytes_received <= 0) {
        perror("recv");
        close(socket);
        pthread_exit(NULL);
    }

    // Set the player's name
    strcpy(player_list[socket].name, buffer);

    // Set the player's last active time
    player_list[socket].last_active = time(NULL);

    // Send a welcome message to the player
    sprintf(buffer, "Welcome to the game, %s!", player_list[socket].name);
    send(socket, buffer, strlen(buffer), 0);

    // Loop until the player quits
    while (1) {

        // Check if the player has been inactive for too long
        time_t current_time = time(NULL);
        if (current_time - player_list[socket].last_active > 60) {
            // The player has been inactive for too long, so remove them from the game
            sem_wait(&player_list_lock);
            player_list[socket].socket = -1;
            sem_post(&player_list_lock);
            close(socket);
            pthread_exit(NULL);
        }

        // Receive a message from the player
        bytes_received = recv(socket, buffer, MAX_MESSAGE_SIZE, 0);
        if (bytes_received <= 0) {
            perror("recv");
            close(socket);
            pthread_exit(NULL);
        }

        // Update the player's last active time
        player_list[socket].last_active = time(NULL);

        // Process the message
        if (strcmp(buffer, "/quit") == 0) {
            // The player has quit the game, so remove them from the game
            sem_wait(&player_list_lock);
            player_list[socket].socket = -1;
            sem_post(&player_list_lock);
            close(socket);
            pthread_exit(NULL);
        } else {
            // The player has sent a message, so broadcast it to all other players
            sem_wait(&player_list_lock);
            for (int i = 0; i < MAX_PLAYERS; i++) {
                if (player_list[i].socket != -1 && player_list[i].socket != socket) {
                    sprintf(player_list[i].message, "%s: %s", player_list[socket].name, buffer);
                    send(player_list[i].socket, player_list[i].message, strlen(player_list[i].message), 0);
                }
            }
            sem_post(&player_list_lock);
        }
    }

    return NULL;
}

int main() {
    int server_socket;
    struct sockaddr_in server_address;
    pthread_t player_threads[MAX_PLAYERS];

    // Initialize the semaphore
    sem_init(&player_list_lock, 0, 1);

    // Create the server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        return 1;
    }

    // Set the server address
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the server socket to the server address
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("bind");
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_socket, 5) == -1) {
        perror("listen");
        return 1;
    }

    // Accept incoming connections
    while (1) {
        int player_socket;
        struct sockaddr_in player_address;
        socklen_t player_address_len = sizeof(player_address);

        // Accept a new connection
        player_socket = accept(server_socket, (struct sockaddr *)&player_address, &player_address_len);
        if (player_socket == -1) {
            perror("accept");
            continue;
        }

        // Find an available player slot
        int player_slot = -1;
        sem_wait(&player_list_lock);
        for (int i = 0; i < MAX_PLAYERS; i++) {
            if (player_list[i].socket == -1) {
                player_slot = i;
                break;
            }
        }
        sem_post(&player_list_lock);

        // If there is no available player slot, send a message to the player
        if (player_slot == -1) {
            const char *message = "The server is full. Please try again later.";
            send(player_socket, message, strlen(message), 0);
            close(player_socket);
            continue;
        }

        // Set the player's socket
        player_list[player_slot].socket = player_socket;

        // Create a new thread for the player
        pthread_create(&player_threads[player_slot], NULL, player_thread, (void *)player_socket);
    }

    // Close the server socket
    close(server_socket);

    // Destroy the semaphore
    sem_destroy(&player_list_lock);

    return 0;
}