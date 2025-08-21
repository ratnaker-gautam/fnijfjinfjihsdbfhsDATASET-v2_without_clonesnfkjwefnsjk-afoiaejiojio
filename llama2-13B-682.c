//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25

int main(void)
{
    int sock, port;
    struct sockaddr_in server_addr;
    char buffer[256];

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
    send(sock, "HELO, grateful client\n", 13, 0);

    // Receive the server's greeting
    recv(sock, buffer, 256, 0);
    printf("Server's greeting: %s\n", buffer);

    // Send a MAIL FROM command
    send(sock, "MAIL FROM:<thankful@example.com>\n", 17, 0);

    // Receive the server's response
    recv(sock, buffer, 256, 0);
    printf("Server's response: %s\n", buffer);

    // Send a RCPT TO command
    send(sock, "RCPT TO:<appreciative@example.com>\n", 17, 0);

    // Receive the server's response
    recv(sock, buffer, 256, 0);
    printf("Server's response: %s\n", buffer);

    // Send a DATA command
    send(sock, "DATA\n", 4, 0);

    // Send the email message
    send(sock, "From: thankful@example.com\n", 17, 0);
    send(sock, "To: appreciative@example.com\n", 17, 0);
    send(sock, "Subject: A grateful email\n", 17, 0);
    send(sock, "Hello, dear recipient!\n", 14, 0);
    send(sock, "I just wanted to express my gratitude for all the wonderful things in my life.\n", 33, 0);
    send(sock, "I hope this email brings a smile to your face and a sense of joy to your heart.\n", 28, 0);
    send(sock, "Thank you for being a part of my life!", 17, 0);

    // Receive the server's response
    recv(sock, buffer, 256, 0);
    printf("Server's response: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}