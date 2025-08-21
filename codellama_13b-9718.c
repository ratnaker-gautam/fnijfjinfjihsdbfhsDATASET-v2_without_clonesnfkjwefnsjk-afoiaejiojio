//Code Llama-13B DATASET v1.0 Category: Networking ; Style: single-threaded
// single-threaded network example program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define PORT 8080

int main() {
    // create socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // bind socket to port
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(PORT);
    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // accept incoming connections
    struct sockaddr_in client_addr;
    int client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // receive data from client
    char buffer[BUF_SIZE];
    memset(buffer, 0, BUF_SIZE);
    int bytes_read = read(client_sock, buffer, BUF_SIZE);
    if (bytes_read < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }

    // send data to client
    char response[] = "Hello, client!";
    int bytes_sent = write(client_sock, response, strlen(response));
    if (bytes_sent < 0) {
        perror("write failed");
        exit(EXIT_FAILURE);
    }

    // close connection
    close(client_sock);

    return 0;
}