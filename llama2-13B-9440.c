//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT_RANGE 1024

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(0),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    int num_ports = PORT_RANGE;
    int port_range[PORT_RANGE];
    for (int i = 0; i < PORT_RANGE; i++) {
        port_range[i] = htons(i + 1);
    }

    if (listen(sock, PORT_RANGE) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < PORT_RANGE; i++) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr*)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        int port = ntohs(client_addr.sin_port);
        printf("Client connected on port %d\n", port);

        char buffer[1024];
        int bytes_read = read(client_sock, buffer, 1024);
        if (bytes_read < 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        }

        printf("Client message: %s\n", buffer);

        char response[] = "Hello, client!";
        send(client_sock, response, strlen(response), 0);

        close(client_sock);
    }

    close(sock);
    return 0;
}