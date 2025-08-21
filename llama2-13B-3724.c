//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CONNECTIONS 1024
#define PORT_RANGE 1024

struct connection {
    int sock;
    char *host;
    int port;
};

void *thread_func(void *arg) {
    struct connection *conn = arg;
    char buffer[4096];
    int recv_len = recv(conn->sock, buffer, sizeof(buffer), 0);
    if (recv_len > 0) {
        printf("Received packet from %s:%d: %s\n", conn->host, conn->port, buffer);
        // Handle the received packet here
    } else if (recv_len == 0) {
        printf("Connection closed by %s:%d\n", conn->host, conn->port);
    } else {
        perror("recv");
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <host> <port_range>\n", argv[0]);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return 2;
    }

    struct connection *connections = calloc(MAX_CONNECTIONS, sizeof(struct connection));
    if (connections == NULL) {
        perror("calloc");
        return 3;
    }

    char *host = argv[1];
    int port_range = atoi(argv[2]);

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        struct connection *conn = &connections[i];
        conn->host = host;
        conn->port = port_range + i;
        conn->sock = socket(AF_INET, SOCK_STREAM, 0);
        if (conn->sock < 0) {
            perror("socket");
            continue;
        }

        // Set up the listening socket
        struct sockaddr_in server_addr = {
            .sin_family = AF_INET,
            .sin_port = htons(conn->port),
            .sin_addr.s_addr = inet_addr(host),
        };
        if (bind(conn->sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("bind");
            close(conn->sock);
            continue;
        }

        // Listen for incoming connections
        if (listen(conn->sock, 1) < 0) {
            perror("listen");
            close(conn->sock);
            continue;
        }

        // Accept an incoming connection
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(conn->sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept");
            close(conn->sock);
            continue;
        }

        // Spawn a new thread to handle the connection
        pthread_t thread;
        if (pthread_create(&thread, NULL, thread_func, (void *)conn) < 0) {
            perror("pthread_create");
            close(client_sock);
            continue;
        }

        // Add the connection to the list
        connections[i].sock = client_sock;
    }

    // Wait for incoming connections
    while (1) {
        sleep(1);
    }

    return 0;
}