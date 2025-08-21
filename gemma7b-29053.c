//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
    struct Node* next;
    char data[MAX_BUFFER_SIZE];
} Node;

Node* insertAtTail(Node* head, char* data) {
    Node* newNode = malloc(sizeof(Node));
    newNode->next = NULL;
    strcpy(newNode->data, data);
    if (head == NULL) {
        head = newNode;
    } else {
        head->next = newNode;
    }
    return head;
}

void proxy(int port) {
    struct sockaddr_in serverSockAddr, clientSockAddr;
    int serverSockFd, clientSockFd, bytesRead, bytesWritten;
    char buffer[MAX_BUFFER_SIZE];
    Node* head = NULL;

    serverSockFd = socket(AF_INET, SOCK_STREAM, htons(port));
    bind(serverSockFd, (struct sockaddr*)&serverSockAddr, sizeof(serverSockAddr));

    while (1) {
        clientSockFd = accept(serverSockFd, (struct sockaddr*)&clientSockAddr, NULL);
        printf("Client connected: %s\n", clientSockAddr.sin_addr.s_addr);

        // Read data from client
        bytesRead = read(clientSockFd, buffer, MAX_BUFFER_SIZE);
        if (bytesRead > 0) {
            insertAtTail(head, buffer);
        }

        // Send data to client
        bytesWritten = write(clientSockFd, head->data, bytesRead);
        if (bytesWritten < 0) {
            perror("Error writing to socket");
        }

        close(clientSockFd);
    }
}

int main() {
    proxy(8080);
    return 0;
}