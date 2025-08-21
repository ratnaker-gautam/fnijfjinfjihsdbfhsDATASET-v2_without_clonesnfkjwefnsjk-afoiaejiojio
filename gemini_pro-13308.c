//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
    // Create a socket for Romeo
    int romeo_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (romeo_sock < 0) {
        perror("Romeo: socket() failed");
        return EXIT_FAILURE;
    }

    // Create a socket for Juliet
    int juliet_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (juliet_sock < 0) {
        perror("Juliet: socket() failed");
        return EXIT_FAILURE;
    }

    // Bind Romeo's socket to the specified port
    struct sockaddr_in romeo_addr;
    memset(&romeo_addr, 0, sizeof(romeo_addr));
    romeo_addr.sin_family = AF_INET;
    romeo_addr.sin_addr.s_addr = INADDR_ANY;
    romeo_addr.sin_port = htons(PORT);
    if (bind(romeo_sock, (struct sockaddr *)&romeo_addr, sizeof(romeo_addr)) < 0) {
        perror("Romeo: bind() failed");
        return EXIT_FAILURE;
    }

    // Bind Juliet's socket to the specified port
    struct sockaddr_in juliet_addr;
    memset(&juliet_addr, 0, sizeof(juliet_addr));
    juliet_addr.sin_family = AF_INET;
    juliet_addr.sin_addr.s_addr = INADDR_ANY;
    juliet_addr.sin_port = htons(PORT);
    if (bind(juliet_sock, (struct sockaddr *)&juliet_addr, sizeof(juliet_addr)) < 0) {
        perror("Juliet: bind() failed");
        return EXIT_FAILURE;
    }

    // Listen for connections on Romeo's socket
    if (listen(romeo_sock, 5) < 0) {
        perror("Romeo: listen() failed");
        return EXIT_FAILURE;
    }

    // Accept a connection from Juliet on Romeo's socket
    int juliet_conn_sock = accept(romeo_sock, NULL, NULL);
    if (juliet_conn_sock < 0) {
        perror("Romeo: accept() failed");
        return EXIT_FAILURE;
    }

    // Accept a connection from Romeo on Juliet's socket
    int romeo_conn_sock = accept(juliet_sock, NULL, NULL);
    if (romeo_conn_sock < 0) {
        perror("Juliet: accept() failed");
        return EXIT_FAILURE;
    }

    // Exchange messages between Romeo and Juliet
    while (1) {
        // Romeo sends a message to Juliet
        char romeo_msg[1024];
        printf("Romeo: Enter a message for Juliet: ");
        fgets(romeo_msg, sizeof(romeo_msg), stdin);
        if (send(juliet_conn_sock, romeo_msg, strlen(romeo_msg), 0) < 0) {
            perror("Romeo: send() failed");
            break;
        }

        // Juliet sends a message to Romeo
        char juliet_msg[1024];
        if (recv(romeo_conn_sock, juliet_msg, sizeof(juliet_msg), 0) < 0) {
            perror("Juliet: recv() failed");
            break;
        }
        printf("Juliet: Romeo says: %s\n", juliet_msg);
    }

    // Close the sockets
    close(romeo_conn_sock);
    close(romeo_sock);
    close(juliet_conn_sock);
    close(juliet_sock);

    return EXIT_SUCCESS;
}