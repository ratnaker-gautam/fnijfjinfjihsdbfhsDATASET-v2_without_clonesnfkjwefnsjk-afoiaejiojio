//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char recv_buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    // Send a HELO message
    send(sock, "HELO client\r\n", 9, 0);

    // Receive the server's greeting
    recv(sock, recv_buffer, 256, 0);
    printf("Server greeting: %s\n", recv_buffer);

    // Send a MAIL FROM command
    send(sock, "MAIL FROM: <user@example.com>\r\n", 16, 0);

    // Receive the server's response
    recv(sock, recv_buffer, 256, 0);
    printf("Server response: %s\n", recv_buffer);

    // Send a RCPT TO command
    send(sock, "RCPT TO: <recipient@example.com>\r\n", 14, 0);

    // Receive the server's response
    recv(sock, recv_buffer, 256, 0);
    printf("Server response: %s\n", recv_buffer);

    // Send a DATA command
    send(sock, "DATA\r\n", 6, 0);

    // Send the email body
    send(sock, "This is the email body\r\n", 17, 0);

    // Send a . command to end the email
    send(sock, ".", 1, 0);

    // Receive the server's response
    recv(sock, recv_buffer, 256, 0);
    printf("Server response: %s\n", recv_buffer);

    // Close the socket
    close(sock);

    return 0;
}