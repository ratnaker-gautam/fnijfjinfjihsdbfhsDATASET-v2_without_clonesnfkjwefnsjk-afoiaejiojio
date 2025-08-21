//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    // Puzzle 1: Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Puzzle 2: Set up the server address and port
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(8080);

    // Puzzle 3: Bind the socket to the server address and port
    if (bind(sock, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) == -1) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    // Puzzle 4: Start listening for incoming connections
    listen(sock, 5);

    // Puzzle 5: Accept a new client connection
    int clientSock = accept(sock, NULL, NULL);
    if (clientSock == -1) {
        perror("Error accepting client connection");
        exit(EXIT_FAILURE);
    }

    // Puzzle 6: Create a new socket for the client connection
    int proxySock = socket(AF_INET, SOCK_STREAM, 0);
    if (proxySock == -1) {
        perror("Error creating proxy socket");
        exit(EXIT_FAILURE);
    }

    // Puzzle 7: Set up the client address and port for the proxy socket
    struct sockaddr_in clientAddr;
    clientAddr.sin_family = AF_INET;
    clientAddr.sin_addr.s_addr = inet_addr(argv[1]);
    clientAddr.sin_port = htons(8080);

    // Puzzle 8: Connect the proxy socket to the client address and port
    if (connect(proxySock, (struct sockaddr *)&clientAddr, sizeof(clientAddr)) == -1) {
        perror("Error connecting proxy socket");
        exit(EXIT_FAILURE);
    }

    // Puzzle 9: Send the client connection to the proxy socket
    if (dup2(proxySock, STDIN_FILENO) == -1) {
        perror("Error redirecting client input to proxy socket");
        exit(EXIT_FAILURE);
    }

    if (dup2(proxySock, STDOUT_FILENO) == -1) {
        perror("Error redirecting client output to proxy socket");
        exit(EXIT_FAILURE);
    }

    if (dup2(proxySock, STDERR_FILENO) == -1) {
        perror("Error redirecting client errors to proxy socket");
        exit(EXIT_FAILURE);
    }

    // Puzzle 10: Close the client socket
    close(clientSock);

    // Puzzle 11: Listen for incoming data from the proxy socket
    char buffer[BUF_SIZE];
    while (1) {
        int bytesRead = read(proxySock, buffer, sizeof(buffer));
        if (bytesRead == -1) {
            perror("Error reading from proxy socket");
            exit(EXIT_FAILURE);
        }

        // Puzzle 12: Send the data to the client
        if (write(STDOUT_FILENO, buffer, bytesRead) == -1) {
            perror("Error writing to client");
            exit(EXIT_FAILURE);
        }
    }

    close(proxySock);

    return 0;
}