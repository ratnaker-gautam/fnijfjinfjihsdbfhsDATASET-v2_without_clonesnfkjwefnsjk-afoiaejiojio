//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server;
    struct sockaddr_in client;
    int addrlen;
    int client_socket[MAX_CLIENTS];
    int max_socket;
    char buffer[BUFFER_SIZE];
    int bytes_received;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(4000);

    // Bind socket to server address
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server started on port 4000\n");

    // Accept incoming connections
    addrlen = sizeof(struct sockaddr_in);
    while (1) {
        bytes_received = recvfrom(sock, buffer, BUFFER_SIZE, 0, (struct sockaddr *)&client, &addrlen);
        if (bytes_received == -1) {
            printf("Error receiving data\n");
            exit(1);
        }

        printf("Received data from %s:%d\n", inet_ntoa(client.sin_addr), ntohs(client.sin_port));

        // Send data back to client
        sendto(sock, buffer, bytes_received, 0, (struct sockaddr *)&client, sizeof(client));
    }

    return 0;
}