//Code Llama-13B DATASET v1.0 Category: Network Packet Monitoring ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <time.h>

#define MAX_PACKET_SIZE 4096

int main() {
    int sock, n;
    struct sockaddr_in server, client;
    char buffer[MAX_PACKET_SIZE];
    socklen_t client_len = sizeof(client);

    // Create socket
    if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Initialize server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind socket to server address
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Socket binding failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming packets...\n");

    while (1) {
        // Receive incoming packet
        n = recvfrom(sock, (char *)buffer, MAX_PACKET_SIZE, 0, (struct sockaddr *)&client, &client_len);

        if (n < 0) {
            perror("Packet reception failed");
            exit(EXIT_FAILURE);
        }

        // Print packet contents
        printf("Received packet from %s:%d\n", inet_ntoa(client.sin_addr), ntohs(client.sin_port));
        printf("Packet contents: %s\n\n", buffer);
    }

    return 0;
}