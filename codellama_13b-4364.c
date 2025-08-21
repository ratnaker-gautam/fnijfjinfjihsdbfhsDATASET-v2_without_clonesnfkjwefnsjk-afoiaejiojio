//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: real-life
// socket_example.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
    int sock, n;
    char buffer[1024];
    struct sockaddr_in server;

    // create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket creation failed");
        exit(1);
    }

    // specify address and port of server
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_port = htons(8000);

    // connect to server
    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) < 0) {
        perror("connection failed");
        exit(1);
    }

    // send a message to the server
    n = write(sock, "Hello, server!", 13);
    if (n < 0) {
        perror("write failed");
        exit(1);
    }

    // receive a message from the server
    n = read(sock, buffer, 1024);
    if (n < 0) {
        perror("read failed");
        exit(1);
    }
    printf("Received message: %s\n", buffer);

    // close the socket
    close(sock);

    return 0;
}