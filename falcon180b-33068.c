//Falcon-180B DATASET v1.0 Category: Networking ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int addrlen = sizeof(client_addr);

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1)
        error_handling("socket failed");

    setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
        error_handling("bind failed");

    if (listen(listen_socket, BACKLOG) == -1)
        error_handling("listen");

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        memset(&client_addr, 0, sizeof(client_addr));
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t *)&addrlen);

        if (client_socket == -1) {
            printf("Connection failed\n");
            continue;
        }

        printf("Connection established with %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        char buffer[1024];
        while (1) {
            memset(buffer, 0, sizeof(buffer));
            if (recv(client_socket, buffer, sizeof(buffer), 0) <= 0) {
                printf("Disconnected\n");
                break;
            }

            printf("Received: %s", buffer);

            if (send(client_socket, buffer, strlen(buffer), 0) == -1) {
                printf("Send failed");
                break;
            }
        }

        close(client_socket);
    }

    return 0;
}

void error_handling(char *message) {
    printf("Error: %s", message);
    exit(0);
}