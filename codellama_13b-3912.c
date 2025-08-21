//Code Llama-13B DATASET v1.0 Category: Building a IMAP Client ; Style: brave
// IMAP Client Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define PORT 143
#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    // Check command-line arguments
    if (argc < 2) {
        printf("Usage: %s hostname\n", argv[0]);
        return 1;
    }

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    // Set up the server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return 1;
    }

    // Send the client greeting
    char greeting[BUFSIZE];
    sprintf(greeting, "* OK [CAPABILITY IMAP4rev1 STARTTLS LOGINDISABLED] IMAP4rev1 server ready\r\n");
    if (send(sock, greeting, strlen(greeting), 0) < 0) {
        perror("send");
        return 1;
    }

    // Receive the server response
    char response[BUFSIZE];
    if (recv(sock, response, BUFSIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    // Parse the response
    if (strstr(response, "* CAPABILITY IMAP4rev1") != NULL) {
        printf("Server supports IMAP4rev1\n");
    } else {
        printf("Server does not support IMAP4rev1\n");
    }

    // Close the socket
    close(sock);

    return 0;
}