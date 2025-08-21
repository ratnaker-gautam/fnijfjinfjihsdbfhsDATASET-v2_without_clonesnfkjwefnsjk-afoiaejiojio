//Falcon2-11B DATASET v1.0 Category: Networking ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define MAX_CLIENTS 10
#define PORT 8080

int main() {
    int listenSocketFD, newSocketFD, numBytesRead, numBytesWritten, numClients;
    struct sockaddr_in serverAddress, clientAddress;
    struct hostent* serverHostInfo;
    char buffer[1024];

    listenSocketFD = socket(AF_INET, SOCK_STREAM, 0);
    if (listenSocketFD < 0) {
        perror("Error creating socket");
        exit(1);
    }

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(listenSocketFD, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    if (listen(listenSocketFD, MAX_CLIENTS) < 0) {
        perror("Error listening on socket");
        exit(1);
    }

    printf("Chat Server is now listening...\n");

    for (numClients = 0; numClients < MAX_CLIENTS; numClients++) {
        newSocketFD = accept(listenSocketFD, (struct sockaddr*)&clientAddress, (socklen_t*)&numBytesRead);
        if (newSocketFD < 0) {
            perror("Error accepting connection");
            exit(1);
        }

        printf("Connection accepted from client: %s:%d\n", inet_ntoa(clientAddress.sin_addr), ntohs(clientAddress.sin_port));

        int clientThreadID = fork();
        if (clientThreadID < 0) {
            perror("Error forking client thread");
            exit(1);
        } else if (clientThreadID == 0) {
            // Child thread
            close(listenSocketFD);
            close(newSocketFD);
            int clientSocketFD = accept(listenSocketFD, (struct sockaddr*)&clientAddress, (socklen_t*)&numBytesRead);
            if (clientSocketFD < 0) {
                perror("Error accepting connection");
                exit(1);
            }

            while (1) {
                numBytesRead = read(clientSocketFD, buffer, sizeof(buffer));
                if (numBytesRead < 0) {
                    perror("Error reading from client");
                    exit(1);
                }

                if (strncmp(buffer, "QUIT", strlen("QUIT")) == 0) {
                    printf("Client: %s:%d disconnected\n", inet_ntoa(clientAddress.sin_addr), ntohs(clientAddress.sin_port));
                    close(clientSocketFD);
                    exit(1);
                } else if (strncmp(buffer, "JOIN", strlen("JOIN")) == 0) {
                    printf("Client: %s:%d joined chat\n", inet_ntoa(clientAddress.sin_addr), ntohs(clientAddress.sin_port));
                } else if (strncmp(buffer, "LEAVE", strlen("LEAVE")) == 0) {
                    printf("Client: %s:%d left chat\n", inet_ntoa(clientAddress.sin_addr), ntohs(clientAddress.sin_port));
                } else if (strncmp(buffer, "MSG", strlen("MSG")) == 0) {
                    printf("Client: %s:%d: %s\n", inet_ntoa(clientAddress.sin_addr), ntohs(clientAddress.sin_port), buffer);
                } else {
                    printf("Client: %s:%d: Unknown command\n", inet_ntoa(clientAddress.sin_addr), ntohs(clientAddress.sin_port));
                }
            }
        } else {
            // Parent thread
            close(listenSocketFD);
            close(newSocketFD);
            char command[256];
            printf("New client connected: %s:%d\n", inet_ntoa(clientAddress.sin_addr), ntohs(clientAddress.sin_port));
            while (1) {
                numBytesRead = read(newSocketFD, command, sizeof(command));
                if (numBytesRead < 0) {
                    perror("Error reading from client");
                    exit(1);
                }
                if (strncmp(command, "QUIT", strlen("QUIT")) == 0) {
                    printf("Client: %s:%d disconnected\n", inet_ntoa(clientAddress.sin_addr), ntohs(clientAddress.sin_port));
                    close(newSocketFD);
                    exit(1);
                } else if (strncmp(command, "JOIN", strlen("JOIN")) == 0) {
                    printf("Client: %s:%d joined chat\n", inet_ntoa(clientAddress.sin_addr), ntohs(clientAddress.sin_port));
                } else if (strncmp(command, "LEAVE", strlen("LEAVE")) == 0) {
                    printf("Client: %s:%d left chat\n", inet_ntoa(clientAddress.sin_addr), ntohs(clientAddress.sin_port));
                } else if (strncmp(command, "MSG", strlen("MSG")) == 0) {
                    printf("Client: %s:%d: %s\n", inet_ntoa(clientAddress.sin_addr), ntohs(clientAddress.sin_port), command);
                } else {
                    printf("Client: %s:%d: Unknown command\n", inet_ntoa(clientAddress.sin_addr), ntohs(clientAddress.sin_port));
                }
            }
        }
    }

    return 0;
}