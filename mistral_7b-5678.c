//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <time.h>

#define PORT 8080
#define KEY 5

int main() {
    int sockfd, newsockfd, client_sockfd;
    struct sockaddr_in server, client;
    char buffer[1025];
    int client_len, encrypted_len;
    char encrypted_message[1025];

    // Initialize server
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        exit(EXIT_FAILURE);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind socket to the port
    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 10);
    printf("Server listening on port %d...\n", PORT);

    // Accept incoming connection
    client_len = sizeof(client);
    client_sockfd = accept(sockfd, (struct sockaddr *)&client, &client_len);
    if (client_sockfd < 0) {
        perror("Error accepting connection");
        exit(EXIT_FAILURE);
    }

    // Receive message from client
    recv(client_sockfd, buffer, sizeof(buffer), 0);
    printf("Received message: %s\n", buffer);

    // Encrypt message
    strcpy(encrypted_message, buffer);
    for (int i = 0; i < strlen(encrypted_message); i++) {
        if (encrypted_message[i] >= 'A' && encrypted_message[i] <= 'Z') {
            encrypted_message[i] = (encrypted_message[i] + KEY) % 26 + 'A';
        } else if (encrypted_message[i] >= 'a' && encrypted_message[i] <= 'z') {
            encrypted_message[i] = (encrypted_message[i] + KEY) % 26 + 'a';
        }
    }

    // Send encrypted message to client
    encrypted_len = strlen(encrypted_message);
    send(client_sockfd, encrypted_message, encrypted_len, 0);

    // Receive encrypted message from client and decrypt it
    recv(client_sockfd, buffer, sizeof(buffer), 0);
    printf("Received encrypted message: %s\n", buffer);

    for (int i = 0; i < encrypted_len; i++) {
        if (buffer[i] >= 'A' && buffer[i] <= 'Z') {
            buffer[i] = (buffer[i] - KEY) % 26 + 'A';
        } else if (buffer[i] >= 'a' && buffer[i] <= 'z') {
            buffer[i] = (buffer[i] - KEY) % 26 + 'a';
        }
    }

    printf("Decrypted message: %s\n", buffer);

    // Close sockets
    close(client_sockfd);
    close(sockfd);

    return 0;
}