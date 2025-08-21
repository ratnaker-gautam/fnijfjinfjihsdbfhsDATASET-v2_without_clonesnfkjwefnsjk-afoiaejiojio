//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define PROXY_PORT 8080

int main() {
    int proxy_socket, client_socket, remote_socket;
    struct sockaddr_in proxy_addr, client_addr, remote_addr;
    char buffer[BUFFER_SIZE];

    proxy_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (proxy_socket == -1) {
        printf("Error creating proxy socket.\n");
        exit(1);
    }

    memset(&proxy_addr, 0, sizeof(proxy_addr));
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    proxy_addr.sin_port = htons(PROXY_PORT);

    if (bind(proxy_socket, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) == -1) {
        printf("Error binding proxy socket.\n");
        exit(1);
    }

    if (listen(proxy_socket, 5) == -1) {
        printf("Error listening on proxy socket.\n");
        exit(1);
    }

    printf("Proxy listening on port %d...\n", PROXY_PORT);

    while (1) {
        client_socket = accept(proxy_socket, (struct sockaddr *)&client_addr, sizeof(client_addr));
        if (client_socket == -1) {
            printf("Error accepting client connection.\n");
            continue;
        }

        remote_addr.sin_family = AF_INET;
        remote_addr.sin_port = htons(80);
        inet_pton(AF_INET, "www.google.com", &remote_addr.sin_addr);

        remote_socket = socket(AF_INET, SOCK_STREAM, 0);
        if (remote_socket == -1) {
            printf("Error creating remote socket.\n");
            close(client_socket);
            continue;
        }

        if (connect(remote_socket, (struct sockaddr *)&remote_addr, sizeof(remote_addr)) == -1) {
            printf("Error connecting to remote server.\n");
            close(client_socket);
            close(remote_socket);
            continue;
        }

        printf("Connected to remote server.\n");

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
            if (bytes_received <= 0) {
                printf("Client disconnected.\n");
                break;
            }

            int bytes_sent = send(remote_socket, buffer, bytes_received, 0);
            if (bytes_sent <= 0) {
                printf("Error sending data to remote server.\n");
                break;
            }

            int bytes_received_remote = recv(remote_socket, buffer, BUFFER_SIZE, 0);
            if (bytes_received_remote <= 0) {
                printf("Remote server disconnected.\n");
                break;
            }

            int bytes_sent_client = send(client_socket, buffer, bytes_received_remote, 0);
            if (bytes_sent_client <= 0) {
                printf("Error sending data to client.\n");
                break;
            }
        }

        close(client_socket);
        close(remote_socket);
    }

    close(proxy_socket);
    return 0;
}