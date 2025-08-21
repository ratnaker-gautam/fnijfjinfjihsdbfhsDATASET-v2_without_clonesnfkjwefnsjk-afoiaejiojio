//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: lively
/* A Simple Web Server in C
 *
 * This program listens on a specified port for incoming HTTP requests and
 * responds with a "Hello, World!" message.
 *
 * Usage:
 *  ./webserver [port]
 *
 * Example:
 *  ./webserver 8080
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CONNECTIONS 5

void error_handling(const char *message);

int main(int argc, char *argv[]) {
    int sock;
    int client_sock;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    int addrlen;
    char message[100];

    // Create socket
    sock = socket(PF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        error_handling("socket() error");
    }

    // Initialize address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    // Bind address to socket
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        error_handling("bind() error");
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CONNECTIONS) == -1) {
        error_handling("listen() error");
    }

    printf("Server started on port %d\n", PORT);

    while (1) {
        // Accept incoming connection
        addrlen = sizeof(client_addr);
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &addrlen);
        if (client_sock == -1) {
            error_handling("accept() error");
        }

        // Read message from client
        read(client_sock, message, sizeof(message));
        printf("Received message: %s\n", message);

        // Send response message
        char *response = "Hello, World!\n";
        write(client_sock, response, strlen(response));

        // Close connection
        close(client_sock);
    }

    close(sock);
    return 0;
}

void error_handling(const char *message) {
    fprintf(stderr, "%s\n", message);
    exit(1);
}