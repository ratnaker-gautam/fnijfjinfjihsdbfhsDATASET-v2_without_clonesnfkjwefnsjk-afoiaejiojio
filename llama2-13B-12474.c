//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 100
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, MAX_CLIENT_CONNECTIONS);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);

        if (client_sock < 0) {
            perror("accept() failed");
            continue;
        }

        char buffer[BUFFER_SIZE];
        int bytes_read = read(client_sock, buffer, BUFFER_SIZE);

        if (bytes_read < 0) {
            perror("read() failed");
            close(client_sock);
            continue;
        }

        printf("Client message: %s\n", buffer);

        char *message = "Hello, client!";
        int bytes_written = write(client_sock, message, strlen(message));

        if (bytes_written < 0) {
            perror("write() failed");
            close(client_sock);
            continue;
        }

        close(client_sock);
    }

    close(sock);
    return 0;
}