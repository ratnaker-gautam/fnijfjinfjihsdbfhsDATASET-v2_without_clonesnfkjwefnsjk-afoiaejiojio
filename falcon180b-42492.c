//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define MAX_DATA_SIZE 1024

int main() {
    int sock, len, n, sd;
    struct sockaddr_in server_addr, client_addr;
    char data[MAX_DATA_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind socket to address
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 5) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        // Accept incoming connection
        len = sizeof(client_addr);
        sd = accept(sock, (struct sockaddr *)&client_addr, &len);
        if (sd == -1) {
            printf("Error accepting connection\n");
            exit(1);
        }

        // Receive data from client
        n = recv(sd, data, MAX_DATA_SIZE, 0);
        if (n == -1) {
            printf("Error receiving data\n");
            exit(1);
        }

        // Send data back to client
        send(sd, data, n, 0);

        // Close connection
        close(sd);
    }

    return 0;
}