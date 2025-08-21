//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 25
#define HOST "smtp.example.com"

struct mail_message {
    char *from;
    char *to;
    char *subject;
    char *body;
};

int main(void) {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[256];
    struct mail_message message;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, HOST, &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(1);
    }

    // Set up the mail message
    message.from = "peace@example.com";
    message.to = "love@example.com";
    message.subject = "A message of peace";
    message.body = "May all beings find peace and love.";

    // Send the mail message
    send(sock, message.body, strlen(message.body), 0);

    // Receive the response
    recv(sock, buffer, 256, 0);

    // Print the response
    printf("Server response: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}