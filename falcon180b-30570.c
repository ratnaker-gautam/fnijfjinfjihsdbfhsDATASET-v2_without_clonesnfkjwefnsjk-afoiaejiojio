//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080

void error(const char* msg) {
    perror(msg);
    exit(1);
}

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        error("socket failed");
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        error("bind failed");
    }

    if (listen(server_socket, 5) == -1) {
        error("listen failed");
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            error("accept failed");
        }

        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));

        while (1) {
            int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
            if (bytes_received <= 0) {
                break;
            }

            printf("Client sent: %s\n", buffer);

            char* message = "Server received your message!";
            send(client_socket, message, strlen(message), 0);
        }

        close(client_socket);
    }

    close(server_socket);
    return 0;
}