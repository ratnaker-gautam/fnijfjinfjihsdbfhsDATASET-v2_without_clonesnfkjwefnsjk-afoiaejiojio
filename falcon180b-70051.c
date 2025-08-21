//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <pthread.h>

#define MAX_PLAYERS 10
#define MAX_NAME_LENGTH 20
#define MAX_MESSAGE_LENGTH 100

// Struct to hold player information
typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
    int id;
} Player;

// Struct to hold message information
typedef struct {
    char text[MAX_MESSAGE_LENGTH];
    int playerId;
} Message;

// Global variables
Player players[MAX_PLAYERS];
int numPlayers;
Message messages[100];
int numMessages;
pthread_mutex_t messageMutex = PTHREAD_MUTEX_INITIALIZER;

void* handleMessages(void* arg) {
    while (1) {
        pthread_mutex_lock(&messageMutex);
        if (numMessages > 0) {
            Message message = messages[0];
            printf("%s (%d): %s\n", message.text, message.playerId, players[message.playerId].name);
            numMessages--;
            for (int i = 0; i < numMessages; i++) {
                messages[i] = messages[i + 1];
            }
        }
        pthread_mutex_unlock(&messageMutex);
        usleep(100000); // Sleep for a short time to reduce CPU usage
    }
    return NULL;
}

void broadcastMessage(int playerId, char* text) {
    Message message;
    strcpy(message.text, text);
    message.playerId = playerId;

    pthread_mutex_lock(&messageMutex);
    messages[numMessages] = message;
    numMessages++;
    pthread_mutex_unlock(&messageMutex);
}

void addPlayer(char* name) {
    int id = numPlayers;
    numPlayers++;

    strcpy(players[id].name, name);
    players[id].score = 0;
    players[id].id = id;

    printf("%s joined the game!\n", name);
}

int main() {
    srand(time(NULL));

    numPlayers = 0;

    while (numPlayers < 2) {
        addPlayer("Player");
    }

    pthread_t threadId;
    pthread_create(&threadId, NULL, handleMessages, NULL);

    char input[100];
    while (1) {
        printf("Enter your message: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline character

        int senderId = rand() % numPlayers;
        broadcastMessage(senderId, input);
    }

    return 0;
}