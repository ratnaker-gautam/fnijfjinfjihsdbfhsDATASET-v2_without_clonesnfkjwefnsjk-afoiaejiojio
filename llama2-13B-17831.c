//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define MAX_LENGTH 1024
#define PORT 25

int main() {
    int sock, pid;
    struct sockaddr_in server;
    char buffer[MAX_LENGTH];
    char *message;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("smtp.gmail.com");
    server.sin_port = htons(PORT);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect failed");
        exit(1);
    }

    // Send the HELO command
    message = "HELO invasive-client";
    send(sock, message, strlen(message), 0);

    // Receive the response
    recv(sock, buffer, MAX_LENGTH, 0);

    // Print the response
    printf("Server: %s\n", buffer);

    // Send the MAIL FROM command
    message = "MAIL FROM: <invasive-client@example.com>";
    send(sock, message, strlen(message), 0);

    // Receive the response
    recv(sock, buffer, MAX_LENGTH, 0);

    // Print the response
    printf("Server: %s\n", buffer);

    // Send the RCPT TO command
    message = "RCPT TO: <recipient@example.com>";
    send(sock, message, strlen(message), 0);

    // Receive the response
    recv(sock, buffer, MAX_LENGTH, 0);

    // Print the response
    printf("Server: %s\n", buffer);

    // Send the DATA command
    message = "DATA\r\nContent-Type: text/plain; charset=UTF-8\r\n\r\nHello, world!";
    send(sock, message, strlen(message), 0);

    // Receive the response
    recv(sock, buffer, MAX_LENGTH, 0);

    // Print the response
    printf("Server: %s\n", buffer);

    // Send the QUIT command
    message = "QUIT\r\n";
    send(sock, message, strlen(message), 0);

    // Receive the response
    recv(sock, buffer, MAX_LENGTH, 0);

    // Print the response
    printf("Server: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}