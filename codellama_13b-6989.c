//Code Llama-13B DATASET v1.0 Category: Socket programming ; Style: shape shifting
// Shape-shifting socket program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int sock, new_sock;
    struct sockaddr_in addr, new_addr;
    socklen_t addr_len = sizeof(struct sockaddr_in);
    char buf[1024];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Bind socket
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(sock, (struct sockaddr *)&addr, sizeof(struct sockaddr_in)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Server listening on port 8080...\n");

    // Accept incoming connections
    new_sock = accept(sock, (struct sockaddr *)&new_addr, &addr_len);
    if (new_sock < 0) {
        perror("accept");
        exit(1);
    }

    // Receive data from the client
    while (1) {
        memset(buf, 0, 1024);
        if (recv(new_sock, buf, 1024, 0) < 0) {
            perror("recv");
            exit(1);
        }
        printf("Received from client: %s\n", buf);
    }

    // Close the socket
    close(new_sock);
    close(sock);
    return 0;
}