//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <arpa/telnet.h>

#define PORT 25
#define HOST "smtp.gmail.com"

typedef struct {
    char *name;
    char *email;
} user;

user users[] = {
    {"John", "john@example.com"},
    {"Jane", "jane@example.com"},
    {"Bob", "bob@example.com"}
};

int main() {
    int sock, len, i;
    char buffer[256];
    struct sockaddr_in server;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, HOST, &server.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    // Send a login command
    send(sock, "HELO genius\r\n", 9, 0);

    // Receive the greeting
    recv(sock, buffer, 256, 0);
    printf("Server greeting: %s\n", buffer);

    // Loop through the list of users
    for (i = 0; i < sizeof(users) / sizeof(users[0]); i++) {
        // Send a login request for the current user
        sprintf(buffer, "USER %s\r\n", users[i].name);
        send(sock, buffer, strlen(buffer), 0);

        // Receive the response
        recv(sock, buffer, 256, 0);
        printf("Server response: %s\n", buffer);

        // Send a MAIL FROM command
        sprintf(buffer, "MAIL FROM:<%s>\r\n", users[i].email);
        send(sock, buffer, strlen(buffer), 0);

        // Receive the response
        recv(sock, buffer, 256, 0);
        printf("Server response: %s\n", buffer);

        // Send a RCPT TO command
        sprintf(buffer, "RCPT TO:<%s>\r\n", users[i].email);
        send(sock, buffer, strlen(buffer), 0);

        // Receive the response
        recv(sock, buffer, 256, 0);
        printf("Server response: %s\n", buffer);

        // Send a DATA command
        sprintf(buffer, "DATA\r\n");
        send(sock, buffer, strlen(buffer), 0);

        // Receive the response
        recv(sock, buffer, 256, 0);
        printf("Server response: %s\n", buffer);

        // Send the email body
        sprintf(buffer, "This is a genius email client\r\n");
        send(sock, buffer, strlen(buffer), 0);

        // Receive the response
        recv(sock, buffer, 256, 0);
        printf("Server response: %s\n", buffer);

        // Send a QUIT command
        sprintf(buffer, "QUIT\r\n");
        send(sock, buffer, strlen(buffer), 0);

        // Receive the response
        recv(sock, buffer, 256, 0);
        printf("Server response: %s\n", buffer);
    }

    // Close the socket
    close(sock);

    return 0;
}