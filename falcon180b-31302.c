//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define MAX_CONNECTIONS 100

struct connection {
    int sock;
    struct sockaddr_in address;
    char buffer[BUF_SIZE];
    int buffer_len;
    int is_connected;
};

void handle_connection(int sock) {
    char buffer[BUF_SIZE];
    int bytes_received;

    while ((bytes_received = recv(sock, buffer, BUF_SIZE, 0)) > 0) {
        // Process the received data here
        send(sock, buffer, bytes_received, 0);
    }

    close(sock);
}

int main() {
    int listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(8080);

    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        return 1;
    }

    if (listen(listen_sock, MAX_CONNECTIONS) == -1) {
        printf("Error listening on socket\n");
        return 1;
    }

    printf("Server started on port 8080\n");

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t addr_len = sizeof(client_addr);
        int client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &addr_len);

        if (client_sock == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        struct connection *conn = malloc(sizeof(struct connection));
        if (conn == NULL) {
            printf("Error allocating memory for connection\n");
            close(client_sock);
            continue;
        }

        conn->sock = client_sock;
        conn->address = client_addr;
        conn->buffer_len = 0;
        conn->is_connected = 1;

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_connection, conn);
    }

    return 0;
}