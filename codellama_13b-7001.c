//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: puzzling
/*
 * This program demonstrates a simple client-server model using sockets in C.
 * The client sends a request to the server, and the server responds with a message.
 * The client and server can be run on the same machine or different machines.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_BUF 1024

int main(int argc, char *argv[]) {
    // create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // initialize the server address
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("inet_pton failed");
        exit(1);
    }

    // connect to the server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    // send a request to the server
    char request[] = "Hello, world!";
    if (send(sock, request, strlen(request), 0) < 0) {
        perror("send failed");
        exit(1);
    }

    // receive the response from the server
    char buffer[MAX_BUF];
    int n = recv(sock, buffer, MAX_BUF, 0);
    if (n < 0) {
        perror("recv failed");
        exit(1);
    }

    // print the response
    printf("Server response: %s\n", buffer);

    // close the socket
    close(sock);

    return 0;
}