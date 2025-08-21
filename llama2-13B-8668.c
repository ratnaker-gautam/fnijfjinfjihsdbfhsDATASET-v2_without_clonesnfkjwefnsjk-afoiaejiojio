//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <IP_ADDRESS>\n", argv[0]);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 1;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // default port for HTTP
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr); // IPv4 address of the target

    int result = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (result < 0) {
        perror("connect() failed");
        return 1;
    }

    for (int i = 1; i <= PORT_RANGE; i++) {
        struct sockaddr_in client_addr;
        client_addr.sin_family = AF_INET;
        client_addr.sin_port = htons(i);
        inet_pton(AF_INET, argv[1], &client_addr.sin_addr);

        int client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("socket() failed");
            continue;
        }

        result = connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr));
        if (result < 0) {
            perror("connect() failed");
            close(client_sock);
            continue;
        }

        char buffer[1024];
        recv(client_sock, buffer, 1024, 0);
        printf("%d is open\n", i);
        close(client_sock);
    }

    close(sock);
    return 0;
}