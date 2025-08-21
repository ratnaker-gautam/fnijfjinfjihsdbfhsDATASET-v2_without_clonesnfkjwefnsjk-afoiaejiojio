//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: ephemeral
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define SERVER_PORT 8080

void handle_connection(int socket) {
    char buffer[100];
    int read_bytes = read(socket, buffer, 100);
    if (read_bytes == -1) {
        perror("read error");
        close(socket);
        return;
    }
    printf("Received: %s\n", buffer);
    int write_bytes = write(socket, "Hello, world!", 13);
    if (write_bytes == -1) {
        perror("write error");
        close(socket);
        return;
    }
    printf("Sent: Hello, world!\n");
    close(socket);
}

int main(int argc, char *argv[]) {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket error");
        exit(1);
    }
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    server_address.sin_port = htons(SERVER_PORT);
    int bind_result = bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address));
    if (bind_result == -1) {
        perror("bind error");
        exit(1);
    }
    int listen_result = listen(server_socket, 5);
    if (listen_result == -1) {
        perror("listen error");
        exit(1);
    }
    printf("Server listening on port %d...\n", SERVER_PORT);
    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
            perror("accept error");
            exit(1);
        }
        handle_connection(client_socket);
    }
    return 0;
}