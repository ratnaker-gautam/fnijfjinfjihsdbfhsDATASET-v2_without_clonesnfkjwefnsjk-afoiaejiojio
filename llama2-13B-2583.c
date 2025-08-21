//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_CONNECTIONS 100

int main(int argc, char *argv[]) {
    int sock, port, i;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    if (argc < 2) {
        printf("Usage: %s <target_ip>\n", argv[0]);
        return 1;
    }

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return 2;
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(argv[1]);
    server.sin_port = htons(8080);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connect failed");
        return 3;
    }

    // Set up the client address
    memset(&client, 0, sizeof(client));
    client.sin_family = AF_INET;
    client.sin_addr.s_addr = INADDR_ANY;
    client.sin_port = htons(0);

    // Scan for open ports
    for (port = 1; port < PORT_RANGE; port++) {
        // Set the client port
        client.sin_port = htons(port);

        // Connect to the server
        if (connect(sock, (struct sockaddr *)&client, sizeof(client)) >= 0) {
            // Print the open port
            printf("Port %d is open\n", ntohs(client.sin_port));
        }
    }

    // Close the socket
    close(sock);

    return 0;
}