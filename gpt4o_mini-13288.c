//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <time.h>

// Define a structure for a Player
typedef struct {
    int sock;
    char name[20];
    int room;
} Player;

#define MAX_PLAYERS 4
#define PORT 8080

// Game rooms and events
const char *rooms[] = {
    "Living Room - It's eerie and quiet.",
    "Kitchen - The fridge door creaks open!",
    "Basement - You hear whispers.",
    "Attic - Cobwebs cloud your vision."
};

const char *events[] = {
    "A ghost appears and scares you!",
    "You found a spooky artifact!",
    "The lights flicker - something's in the corner!",
    "A strange noise echoes in the distance."
};

Player players[MAX_PLAYERS];
int playerCount = 0;
pthread_mutex_t lock;

void *handlePlayer(void *arg);
void sendToAll(const char *message);
void broadcastPlayerInfo();

int main() {
    int server_sock, new_sock;
    struct sockaddr_in server, client;
    socklen_t client_size = sizeof(client);

    // Initialize the mutex lock
    pthread_mutex_init(&lock, NULL);

    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("Could not create socket");
        return 1;
    }

    server.sin_family = AF_INET; 
    server.sin_addr.s_addr = INADDR_ANY; 
    server.sin_port = htons(PORT);

    if (bind(server_sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Bind failed");
        return 1;
    }
    listen(server_sock, 3);
    printf("Waiting for players to join...\n");

    while (playerCount < MAX_PLAYERS) {
        new_sock = accept(server_sock, (struct sockaddr *)&client, &client_size);
        if (new_sock < 0) {
            perror("Failed to accept connection");
            continue;
        }

        pthread_mutex_lock(&lock);
        players[playerCount].sock = new_sock;
        snprintf(players[playerCount].name, 20, "Player%d", playerCount + 1);
        players[playerCount].room = 0;  // Start in Living Room
        playerCount++;
        pthread_mutex_unlock(&lock);

        printf("%s has joined the game!\n", players[playerCount - 1].name);
        sendToAll("A new player has joined!");

        pthread_t thread;
        pthread_create(&thread, NULL, handlePlayer, (void *)&players[playerCount - 1]);
    }
    close(server_sock);
    pthread_mutex_destroy(&lock);
    return 0;
}

void *handlePlayer(void *arg) {
    Player *player = (Player *)arg;
    char buffer[256];
    int bytes_read;
    
    // Send initial room information
    send(player->sock, rooms[player->room], strlen(rooms[player->room]), 0);
    
    while (1) {
        if ((bytes_read = recv(player->sock, buffer, sizeof(buffer), 0)) <= 0) {
            break;
        }
        buffer[bytes_read] = '\0';
        
        if (strcmp(buffer, "exit") == 0) {
            printf("%s has left the game.\n", player->name);
            break;
        }

        int event = rand() % 4;
        snprintf(buffer, sizeof(buffer), "%s: %s\n", player->name, events[event]);
        printf("%s", buffer);
        sendToAll(buffer);
    }

    close(player->sock);
    return NULL;
}

void sendToAll(const char *message) {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < playerCount; i++) {
        send(players[i].sock, message, strlen(message), 0);
    }
    pthread_mutex_unlock(&lock);
}