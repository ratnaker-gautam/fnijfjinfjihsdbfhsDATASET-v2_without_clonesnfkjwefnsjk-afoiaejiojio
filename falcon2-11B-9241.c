//Falcon2-11B DATASET v1.0 Category: Networking ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

int main(int argc, char **argv) {
    struct sockaddr_in serverAddr;
    int sock, n;
    char buffer[256];

    // Initialize the server address structure
    memset((char *)&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    if (argc > 1) {
        serverAddr.sin_addr.s_addr = inet_addr(argv[1]);
    } else {
        serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    }

    // Create the socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    // Send the message to the server
    strcpy(buffer, "Hello, server!");
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("ERROR sending message");
        exit(1);
    }

    // Receive the response from the server
    memset(buffer, 0, sizeof(buffer));
    if ((n = recv(sock, buffer, sizeof(buffer), 0)) < 0) {
        perror("ERROR receiving message");
        exit(1);
    }

    // Print the response
    printf("Server responded: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}