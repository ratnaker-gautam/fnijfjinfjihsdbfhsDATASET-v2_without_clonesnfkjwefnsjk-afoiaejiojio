//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 25
#define MAX_LINE 1024

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

int main(void) {
    int sock, port;
    struct email email;
    char buffer[MAX_LINE];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        exit(EXIT_FAILURE);
    }

    // Read the email from the client
    printf("Enter email address: ");
    fgets(buffer, MAX_LINE, stdin);
    email.from = buffer;

    printf("Enter email address: ");
    fgets(buffer, MAX_LINE, stdin);
    email.to = buffer;

    printf("Enter subject: ");
    fgets(buffer, MAX_LINE, stdin);
    email.subject = buffer;

    printf("Enter message: ");
    fgets(buffer, MAX_LINE, stdin);
    email.message = buffer;

    // Send the email to the server
    send(sock, email.from, strlen(email.from), 0);
    send(sock, email.to, strlen(email.to), 0);
    send(sock, email.subject, strlen(email.subject), 0);
    send(sock, email.message, strlen(email.message), 0);

    // Receive the response from the server
    char response[MAX_LINE];
    recv(sock, response, MAX_LINE, 0);
    printf("Server response: %s\n", response);

    // Close the socket
    close(sock);

    return 0;
}