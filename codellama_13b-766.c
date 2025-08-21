//Code Llama-13B DATASET v1.0 Category: Network Packet Monitoring ; Style: retro
/*
 * C Network Packet Monitoring Example Program in Retro Style
 *
 * Usage: ./packet_monitor
 *
 * Author: [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, n;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[BUF_SIZE];

    /* Create a socket */
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(1);
    }

    /* Initialize the server address */
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    /* Bind the socket to the address */
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    /* Listen for incoming connections */
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Waiting for incoming connections...\n");

    /* Accept an incoming connection */
    if ((n = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
        perror("accept failed");
        exit(1);
    }

    printf("Connection accepted from %s\n", inet_ntoa(client.sin_addr));

    /* Receive data from the client */
    while ((n = recv(n, buffer, BUF_SIZE, 0)) > 0) {
        printf("Received packet: %s\n", buffer);
    }

    /* Close the socket */
    close(sock);

    return 0;
}