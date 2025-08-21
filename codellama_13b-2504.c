//Code Llama-13B DATASET v1.0 Category: Building a SMTP Client ; Style: peaceful
/*
 * A simple SMTP client program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 25 // default SMTP port

int main(int argc, char *argv[]) {
    // check if the correct number of arguments is provided
    if (argc != 3) {
        printf("Usage: %s <host> <recipient>\n", argv[0]);
        return 1;
    }

    // create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket()");
        return 1;
    }

    // fill in the server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect()");
        return 1;
    }

    // send the HELO command
    char buffer[1024];
    sprintf(buffer, "HELO %s\r\n", argv[1]);
    send(sock, buffer, strlen(buffer), 0);

    // send the MAIL FROM command
    sprintf(buffer, "MAIL FROM:<%s>\r\n", argv[2]);
    send(sock, buffer, strlen(buffer), 0);

    // send the RCPT TO command
    sprintf(buffer, "RCPT TO:<%s>\r\n", argv[3]);
    send(sock, buffer, strlen(buffer), 0);

    // send the DATA command
    send(sock, "DATA\r\n", 5, 0);

    // send the message
    char *message = "This is a test message\r\n";
    send(sock, message, strlen(message), 0);

    // send the terminating .
    send(sock, ".", 1, 0);

    // send the QUIT command
    send(sock, "QUIT\r\n", 5, 0);

    // close the socket
    close(sock);

    return 0;
}