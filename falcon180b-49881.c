//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX 1024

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

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        error_handling("bind failed");

    if (listen(listen_socket, 3) < 0)
        error_handling("listen");

    while (1) {
        printf("Waiting for connections...\n");
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

        if (client_socket < 0)
            error_handling("accept");

        char buffer[MAX];
        memset(buffer, 0, MAX);

        if (recv(client_socket, buffer, MAX, 0) <= 0)
            error_handling("recv");

        printf("Received message: %s\n", buffer);

        send(client_socket, "Message received", strlen("Message received"), 0);
        close(client_socket);
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(0);
}