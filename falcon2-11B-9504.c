//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

int main() {
    int listenSocketFD, clientSocketFD;
    struct sockaddr_in serverAddress;
    char buffer[1024];
    struct sockaddr_in clientAddress;
    int clientAddressLength;

    // Create socket
    listenSocketFD = socket(AF_INET, SOCK_STREAM, 0);
    if (listenSocketFD == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(8080);

    // Bind socket
    if (bind(listenSocketFD, (struct sockaddr *)&serverAddress, sizeof(serverAddress)) == -1) {
        perror("Error on binding");
        exit(EXIT_FAILURE);
    }

    // Listen
    listen(listenSocketFD, 5);

    printf("Listening for connections\n");

    while (1) {
        // Accept connection
        clientSocketFD = accept(listenSocketFD, (struct sockaddr *)&clientAddress, (socklen_t*)&clientAddressLength);
        if (clientSocketFD == -1) {
            perror("Error on accept");
            exit(EXIT_FAILURE);
        }

        printf("Connected with %s:%d\n", inet_ntoa(clientAddress.sin_addr), ntohs(clientAddress.sin_port));

        // Receive message from client
        recv(clientSocketFD, buffer, sizeof(buffer), 0);

        // Send message back to client
        send(clientSocketFD, buffer, sizeof(buffer), 0);

        // Close connection
        close(clientSocketFD);
    }

    return 0;
}