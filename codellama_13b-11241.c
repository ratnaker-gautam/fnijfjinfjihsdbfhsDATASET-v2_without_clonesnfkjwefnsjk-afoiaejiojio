//Code Llama-13B DATASET v1.0 Category: Building a POP3 Client ; Style: satisfied
// Building a POP3 Client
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
#define BUF_SIZE 1024

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <server> <username>\n", argv[0]);
        return 1;
    }

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return 1;
    }

    // Connect to the server
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return 1;
    }

    // Send the username and password
    char buf[BUF_SIZE];
    snprintf(buf, BUF_SIZE, "USER %s\r\n", argv[2]);
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the response
    if (recv(sock, buf, BUF_SIZE, 0) == -1) {
        perror("recv");
        return 1;
    }

    // Check if the username is valid
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Invalid username\n");
        return 1;
    }

    // Send the password
    snprintf(buf, BUF_SIZE, "PASS %s\r\n", getpass("Password: "));
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the response
    if (recv(sock, buf, BUF_SIZE, 0) == -1) {
        perror("recv");
        return 1;
    }

    // Check if the password is valid
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "Invalid password\n");
        return 1;
    }

    // Send the QUIT command
    snprintf(buf, BUF_SIZE, "QUIT\r\n");
    if (send(sock, buf, strlen(buf), 0) == -1) {
        perror("send");
        return 1;
    }

    // Receive the response
    if (recv(sock, buf, BUF_SIZE, 0) == -1) {
        perror("recv");
        return 1;
    }

    // Check if the QUIT command is successful
    if (strncmp(buf, "+OK", 3) != 0) {
        fprintf(stderr, "QUIT command failed\n");
        return 1;
    }

    // Close the socket
    close(sock);

    return 0;
}