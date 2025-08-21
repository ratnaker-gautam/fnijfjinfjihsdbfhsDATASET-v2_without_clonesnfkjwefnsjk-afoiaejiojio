//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUF_SIZE 1024

int main(void) {
    int sock_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buf[BUF_SIZE];

    // create socket
    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd == -1) {
        perror("socket");
        exit(1);
    }

    // bind socket to port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // listen for incoming connections
    if (listen(sock_fd, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Chat server listening on port %d\n", PORT);

    while (1) {
        // accept incoming connection
        client_fd = accept(sock_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd == -1) {
            perror("accept");
            exit(1);
        }

        // receive message from client
        recv(client_fd, buf, BUF_SIZE, 0);
        printf("Received message from client: %s\n", buf);

        // send message back to client
        send(client_fd, buf, strlen(buf), 0);

        // close connection
        close(client_fd);
    }

    close(sock_fd);
    return 0;
}