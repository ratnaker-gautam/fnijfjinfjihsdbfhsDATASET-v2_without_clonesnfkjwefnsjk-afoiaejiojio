//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define IMAP_PORT 143
#define IMAP_OK_RESPONSE "+OK"

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <hostname> <username>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Initialize the socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set up the socket address structure
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(IMAP_PORT);
    if (inet_pton(AF_INET, argv[1], &addr.sin_addr) != 1) {
        fprintf(stderr, "Invalid hostname: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    // Connect to the IMAP server
    if (connect(sock, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Send the initial "CAPABILITIES" command
    char buf[1024];
    strcpy(buf, "CAPABILITIES\r\n");
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the server
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check if the server responded with an OK message
    if (strncmp(buf, IMAP_OK_RESPONSE, strlen(IMAP_OK_RESPONSE)) != 0) {
        fprintf(stderr, "Server did not respond with an OK message: %s\n", buf);
        return EXIT_FAILURE;
    }

    // Send the "LOGIN" command
    strcpy(buf, "LOGIN ");
    strcat(buf, argv[2]);
    strcat(buf, "\r\n");
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the server
    if (recv(sock, buf, sizeof(buf), 0) == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Check if the server responded with an OK message
    if (strncmp(buf, IMAP_OK_RESPONSE, strlen(IMAP_OK_RESPONSE)) != 0) {
        fprintf(stderr, "Server did not respond with an OK message: %s\n", buf);
        return EXIT_FAILURE;
    }

    // Send the "LIST" command
    strcpy(buf, "LIST \"\" *\r\n");
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive the response from the server
    while (1) {
        if (recv(sock, buf, sizeof(buf), 0) == -1) {
            perror("recv");
            return EXIT_FAILURE;
        }

        // Check if the server responded with an OK message
        if (strncmp(buf, IMAP_OK_RESPONSE, strlen(IMAP_OK_RESPONSE)) == 0) {
            break;
        }

        // Print the response from the server
        printf("%s", buf);
    }

    // Close the socket
    close(sock);

    return EXIT_SUCCESS;
}