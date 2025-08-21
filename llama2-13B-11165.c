//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_LENGTH 512

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_address;
    char message[MAX_LENGTH];

    // Connect to the server
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(25);
    inet_pton(AF_INET, "127.0.0.1", &server_address.sin_addr);
    connect(sock, (struct sockaddr *)&server_address, sizeof(server_address));

    // Send a HELO command
    send(sock, "HELLO\r\n", 8, 0);

    // Receive the server's greeting
    recv(sock, message, MAX_LENGTH, 0);

    // Print the received message
    printf("Server says: %s\n", message);

    // Send a MAIL FROM command
    send(sock, "MAIL FROM:< surpriseclient@example.com>\r\n", 24, 0);

    // Receive the server's response
    recv(sock, message, MAX_LENGTH, 0);

    // Print the received message
    printf("Server says: %s\n", message);

    // Send a RCPT TO command
    send(sock, "RCPT TO:<recipient@example.com>\r\n", 23, 0);

    // Receive the server's response
    recv(sock, message, MAX_LENGTH, 0);

    // Print the received message
    printf("Server says: %s\n", message);

    // Send a DATA command
    send(sock, "DATA\r\n", 8, 0);

    // Send the email body
    send(sock, "This is an email sent using the surpriseclient\r\n", 44, 0);

    // Send the email attachment
    send(sock, "attachment; filename=\"surprise.txt\"\r\n", 32, 0);

    // Send the email footer
    send(sock, ".\r\n", 2, 0);

    // Receive the server's response
    recv(sock, message, MAX_LENGTH, 0);

    // Print the received message
    printf("Server says: %s\n", message);

    // Close the socket
    close(sock);

    return 0;
}