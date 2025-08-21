//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_SIZE 1024
#define PORT 25

int main(int argc, char *argv[]) {
    int sock = 0;
    struct sockaddr_in server;
    char buffer[MAX_SIZE];
    char recipient[50];
    char message[100];

    // Initialize socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up server address
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection failed");
        exit(1);
    }

    // Get recipient and message from user
    printf("Enter recipient: ");
    fgets(recipient, 50, stdin);
    printf("Enter message: ");
    fgets(message, 100, stdin);

    // Encrypt message
    for (int i = 0; i < strlen(message); i++) {
        message[i] = message[i] ^ 0x7f;
    }

    // Send message
    send(sock, message, strlen(message), 0);

    // Receive response
    recv(sock, buffer, MAX_SIZE, 0);

    // Print response
    printf("Server response: %s\n", buffer);

    // Close socket
    close(sock);

    return 0;
}