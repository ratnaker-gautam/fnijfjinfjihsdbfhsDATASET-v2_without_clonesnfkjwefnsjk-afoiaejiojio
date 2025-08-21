//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOSTNAME_LEN 100

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 1;
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(80),
        .sin_addr.s_addr = INADDR_ANY
    };

    int i = 0;
    char hostname[MAX_HOSTNAME_LEN];
    char buffer[1024];

    while (i < PORT_RANGE) {
        if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("bind() failed");
            break;
        }

        if (listen(sock, 3) < 0) {
            perror("listen() failed");
            break;
        }

        printf("Listening on port %d...\n", i + 1);

        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept() failed");
            break;
        }

        inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
        server_addr.sin_port = htons(i + 1);

        if (connect(client_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("connect() failed");
            break;
        }

        printf("Connected to %s on port %d...\n", inet_ntoa(server_addr.sin_addr), i + 1);

        bzero(buffer, 1024);
        read(client_sock, buffer, 1024);
        printf("Received message from %s: %s\n", inet_ntoa(server_addr.sin_addr), buffer);

        bzero(buffer, 1024);
        write(client_sock, "Hello, world!", 13);

        close(client_sock);
        i++;
    }

    close(sock);
    return 0;
}