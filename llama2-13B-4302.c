//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25
#define HOST "smtp.gmail.com"

int main() {
    int sock, port;
    struct sockaddr_in server;
    char buffer[1024];
    char recipient[100];
    char message[1000];
    int status;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, HOST, &server.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection failed");
        exit(1);
    }

    // Prompt the user for the recipient and message
    printf("Enter recipient: ");
    fgets(recipient, 100, stdin);
    printf("Enter message: ");
    fgets(message, 1000, stdin);

    // Send the email
    send(sock, message, strlen(message), 0);

    // Receive the response
    recv(sock, buffer, 1024, 0);

    // Print the response
    printf("%s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}