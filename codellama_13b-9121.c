//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: careful
// pop3_client.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define POP3_PORT 110
#define POP3_BUF_SIZE 1024

int main(int argc, char *argv[]) {
    // check command-line arguments
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <host> <username>\n", argv[0]);
        return 1;
    }

    // create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    // set up address struct
    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, argv[1], &server.sin_addr) <= 0) {
        fprintf(stderr, "Invalid host address: %s\n", argv[1]);
        return 1;
    }

    // connect to server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect");
        return 1;
    }

    // send username
    char *username = argv[2];
    char buffer[POP3_BUF_SIZE];
    snprintf(buffer, POP3_BUF_SIZE, "USER %s\r\n", username);
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // read response
    if (recv(sock, buffer, POP3_BUF_SIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    // check response
    if (strncmp(buffer, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buffer);
        return 1;
    }

    // send password
    char *password = getpass("Password: ");
    snprintf(buffer, POP3_BUF_SIZE, "PASS %s\r\n", password);
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // read response
    if (recv(sock, buffer, POP3_BUF_SIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    // check response
    if (strncmp(buffer, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buffer);
        return 1;
    }

    // send quit command
    snprintf(buffer, POP3_BUF_SIZE, "QUIT\r\n");
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send");
        return 1;
    }

    // read response
    if (recv(sock, buffer, POP3_BUF_SIZE, 0) < 0) {
        perror("recv");
        return 1;
    }

    // check response
    if (strncmp(buffer, "+OK", 3) != 0) {
        fprintf(stderr, "Error: %s\n", buffer);
        return 1;
    }

    // close socket
    close(sock);

    return 0;
}