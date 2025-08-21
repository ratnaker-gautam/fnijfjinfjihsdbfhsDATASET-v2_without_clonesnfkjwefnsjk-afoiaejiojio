//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: calm
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        return 1;
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(0),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        return 1;
    }

    listen(sock, 3);

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            continue;
        }

        char buffer[256];
        int bytes_read = read(client_sock, buffer, 256);
        if (bytes_read < 0) {
            perror("read failed");
            close(client_sock);
            continue;
        }

        printf("Received message from client: %s\n", buffer);

        // Scan for open ports on the client
        int port = 0;
        for (int i = 0; i < PORT_RANGE; i++) {
            struct sockaddr_in port_addr = {
                .sin_family = AF_INET,
                .sin_port = htons(i),
                .sin_addr = client_addr.sin_addr
            };
            int port_sock = socket(AF_INET, SOCK_STREAM, 0);
            if (port_sock < 0) {
                perror("socket failed");
                continue;
            }
            connect(port_sock, (struct sockaddr *)&port_addr, sizeof(port_addr));
            int status = 0;
            char buffer2[256];
            read(port_sock, buffer2, 256);
            close(port_sock);
            if (status == 0) {
                printf("Port %d is open on the client\n", i);
            }
        }

        close(client_sock);
    }

    return 0;
}