//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: complete
/*
 * A simple TCP/IP echo server that listens on port 7 for incoming connections
 * and echos back any received data.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 7
#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buf[BUFSIZE];

    // Create the server socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    // Accept incoming connections
    if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
        perror("accept failed");
        exit(1);
    }

    // Echo back any received data
    while (1) {
        if (recv(client_sock, buf, BUFSIZE, 0) <= 0) {
            break;
        }
        send(client_sock, buf, strlen(buf), 0);
    }

    // Close the socket
    close(sock);
    close(client_sock);

    return 0;
}