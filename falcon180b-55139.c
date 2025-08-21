//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define TRUE  1
#define FALSE 0
#define PORT  8888
#define BACKLOG 10

int g_server_socket;
int g_client_socket;
int g_client_addr_len;
struct sockaddr_in g_client_addr;

void *handle_client(void *arg) {
    char *response = "HTTP/1.1 200 OK\r\nContent-Length: 11\r\n\r\nHello World";
    send(g_client_socket, response, strlen(response), 0);
    close(g_client_socket);
    pthread_exit(0);
}

int main() {
    int opt = TRUE;
    int addrlen;
    struct sockaddr_in server_addr;
    pthread_t thread_id;

    // Create socket
    g_server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (g_server_socket == -1) {
        printf("socket failed\n");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(g_server_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt))) {
        printf("setsockopt failed\n");
        exit(EXIT_FAILURE);
    }

    // Bind the socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(g_server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("bind failed\n");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(g_server_socket, BACKLOG) < 0) {
        printf("listen failed\n");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        // Accept a new connection
        addrlen = sizeof(g_client_addr);
        g_client_socket = accept(g_server_socket, (struct sockaddr *)&g_client_addr, &addrlen);

        if (g_client_socket == -1) {
            printf("accept failed\n");
            continue;
        }

        // Spawn a new thread to handle the client
        pthread_create(&thread_id, NULL, handle_client, (void *)&g_client_socket);
    }

    close(g_server_socket);
    return 0;
}