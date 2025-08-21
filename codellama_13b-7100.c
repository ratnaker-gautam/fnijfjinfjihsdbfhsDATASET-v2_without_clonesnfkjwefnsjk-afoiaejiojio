//Code Llama-13B DATASET v1.0 Category: Intrusion detection system ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUF_SIZE 1024
#define PORT 8080
#define MAX_CLIENTS 10

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd, new_sockfd, num_clients = 0;
    socklen_t clilen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUF_SIZE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("Error opening socket");

    // Set up server address
    memset((char *) &server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to address
    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0)
        error("Error on binding");

    // Listen for incoming connections
    if (listen(sockfd, MAX_CLIENTS) < 0)
        error("Error on listen");

    printf("Server waiting for connections on port %d...\n", PORT);

    while (1) {
        // Accept incoming connection
        clilen = sizeof(client_addr);
        new_sockfd = accept(sockfd, (struct sockaddr *) &client_addr, &clilen);
        if (new_sockfd < 0)
            error("Error on accept");

        // Get client's IP address
        char *client_ip = inet_ntoa(client_addr.sin_addr);

        printf("New client connected from %s\n", client_ip);

        // Receive message from client
        if (recv(new_sockfd, buffer, BUF_SIZE, 0) < 0)
            error("Error on receive");

        // Check if message is an alert
        if (strncmp(buffer, "ALERT", 5) == 0) {
            // Send alert to all clients
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (i == new_sockfd)
                    continue;

                if (send(i, buffer, BUF_SIZE, 0) < 0)
                    error("Error on send");
            }
        }

        // Close connection with client
        close(new_sockfd);

        num_clients++;
        printf("Total number of clients: %d\n", num_clients);
    }

    return 0;
}