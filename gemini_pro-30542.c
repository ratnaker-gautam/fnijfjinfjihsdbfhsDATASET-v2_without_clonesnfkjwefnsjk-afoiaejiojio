//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: surprised
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <string.h>

#define BUFSIZE 1024

int main() {
    // Get the server's address
    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(12345);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Create a socket and connect to the server
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return 1;
    }
    if (connect(sock, (struct sockaddr *) &server, sizeof(server)) == -1) {
        perror("connect");
        return 1;
    }

    // Send a message to the server
    char *message = "Hello, world!";
    if (send(sock, message, strlen(message), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive a message from the server
    char buffer[BUFSIZE];
    memset(buffer, 0, BUFSIZE);
    if (recv(sock, buffer, BUFSIZE, 0) == -1) {
        perror("recv");
        return 1;
    }

    // Print the message from the server
    printf("The server says: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}