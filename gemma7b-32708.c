//Gemma-7B DATASET v1.0 Category: Interprocess communication ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define MAX_CLIENTS 10

typedef struct ClientData {
    int socketfd;
    char name[20];
    struct ClientData* next;
} ClientData;

ClientData* head = NULL;

void addClient(int socketfd, char* name) {
    ClientData* newClient = malloc(sizeof(ClientData));
    newClient->socketfd = socketfd;
    strcpy(newClient->name, name);
    newClient->next = head;
    head = newClient;
}

void broadcastMessage(char* message) {
    ClientData* client = head;
    while (client) {
        write(client->socketfd, message, strlen(message) + 1);
    }
}

int main() {
    int serverSocketfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    bind(serverSocketfd, NULL, 0);

    int clientSocketfd;
    char clientName[20];

    while (1) {
        clientSocketfd = accept(serverSocketfd, NULL, NULL);
        printf("Client connected: %d\n", clientSocketfd);

        read(clientSocketfd, clientName, 20);
        addClient(clientSocketfd, clientName);

        char message[200];
        while (1) {
            printf("Enter message: ");
            scanf("%s", message);

            broadcastMessage(message);

            if (strcmp(message, "quit") == 0) {
                break;
            }
        }

        close(clientSocketfd);
        printf("Client disconnected: %d\n", clientSocketfd);
    }

    return 0;
}