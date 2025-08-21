//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25
#define MAX_LENGTH 256

struct email {
    char from[50];
    char to[50];
    char subject[50];
    char message[256];
};

int main() {
    int sock;
    struct email email;
    char buffer[256];

    // Initialize the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(1);
    }

    // Set up the server address
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen() failed");
        exit(1);
    }

    // Accept an incoming connection
    sock = accept(sock, NULL, NULL);
    if (sock < 0) {
        perror("accept() failed");
        exit(1);
    }

    // Read the email message from the client
    printf("Welcome to Electronic Mailer!\n");
    fgets(buffer, 256, stdin);
    printf("Subject: %s\n", buffer);
    fgets(buffer, 256, stdin);
    printf("From: %s\n", buffer);
    fgets(buffer, 256, stdin);
    printf("To: %s\n", buffer);
    fgets(buffer, 256, stdin);
    printf("Message: %s\n", buffer);

    // Send the email message to the server
    send(sock, buffer, strlen(buffer), 0);

    // Close the socket
    close(sock);

    return 0;
}