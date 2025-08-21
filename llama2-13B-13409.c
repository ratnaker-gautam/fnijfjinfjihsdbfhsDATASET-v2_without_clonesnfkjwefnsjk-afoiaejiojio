//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_CONNECTIONS 10

struct socket_info {
    int sock;
    int port;
    struct sockaddr_in server_addr;
};

int main(void) {
    int sock, i;
    struct socket_info sockets[MAX_CONNECTIONS];
    char buffer[1024];

    // Initialize sockets
    for (i = 0; i < MAX_CONNECTIONS; i++) {
        sock = socket(AF_INET, SOCK_STREAM, 0);
        sockets[i].sock = sock;
        sockets[i].port = rand() % PORT_RANGE + 1;
        memset(&sockets[i].server_addr, 0, sizeof(struct sockaddr_in));
        sockets[i].server_addr.sin_family = AF_INET;
        sockets[i].server_addr.sin_port = htons(sockets[i].port);
        inet_pton(AF_INET, "127.0.0.1", &sockets[i].server_addr.sin_addr);
    }

    // Connect to the server
    for (i = 0; i < MAX_CONNECTIONS; i++) {
        connect(sockets[i].sock, (struct sockaddr *)&sockets[i].server_addr, sizeof(struct sockaddr_in));
    }

    // Send a request to the server
    for (i = 0; i < MAX_CONNECTIONS; i++) {
        send(sockets[i].sock, "Hello, world!", 13, 0);
    }

    // Receive the response from the server
    for (i = 0; i < MAX_CONNECTIONS; i++) {
        recv(sockets[i].sock, buffer, 1024, 0);
        printf("Received message from port %d: %s\n", sockets[i].port, buffer);
    }

    // Close the sockets
    for (i = 0; i < MAX_CONNECTIONS; i++) {
        close(sockets[i].sock);
    }

    return 0;
}