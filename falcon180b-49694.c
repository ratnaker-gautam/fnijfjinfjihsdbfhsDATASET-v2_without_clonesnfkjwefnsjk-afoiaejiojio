//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define BUFFER_SIZE 1024

void error_handling(const char* message);

int main(int argc, char** argv) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        error_handling("socket failed");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        error_handling("bind failed");
        return 1;
    }

    if (listen(listen_socket, BACKLOG) == -1) {
        error_handling("listen failed");
        return 1;
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        socklen_t addr_size = sizeof(client_addr);
        client_socket = accept(listen_socket, (struct sockaddr*)&client_addr, &addr_size);
        if (client_socket == -1) {
            error_handling("accept failed");
            continue;
        }

        printf("Client connected with IP address %s and port %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
            if (bytes_received <= 0) {
                error_handling("recv failed");
                break;
            }

            printf("Received message: %s\n", buffer);

            int sent_bytes = send(client_socket, buffer, strlen(buffer), 0);
            if (sent_bytes <= 0) {
                error_handling("send failed");
                break;
            }
        }

        close(client_socket);
    }

    close(listen_socket);
    return 0;
}

void error_handling(const char* message) {
    perror(message);
    exit(1);
}