//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: relaxed
// Simple web server
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_BUF 1024

int main(int argc, char *argv[]) {
    int sock, new_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;
    char buf[MAX_BUF];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    // Bind socket to port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(8080);
    if (bind(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) == -1) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connection
    client_len = sizeof(client_addr);
    new_sock = accept(sock, (struct sockaddr *) &client_addr, &client_len);
    if (new_sock == -1) {
        perror("accept");
        exit(1);
    }

    // Receive data from client
    while (1) {
        memset(buf, 0, MAX_BUF);
        if (recv(new_sock, buf, MAX_BUF, 0) == -1) {
            perror("recv");
            exit(1);
        }
        printf("Received: %s\n", buf);
        if (strcmp(buf, "exit") == 0) {
            break;
        }
    }

    // Close connection
    close(new_sock);

    return 0;
}