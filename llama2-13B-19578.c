//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return 1;
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(0),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        return 1;
    }

    listen(sock, 3);

    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("Accept failed");
        return 1;
    }

    struct sockaddr_in client_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(0),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (getpeername(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
        perror("Getpeername failed");
        return 1;
    }

    char address_string[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &client_addr.sin_addr, address_string, sizeof(address_string));
    printf("Client address: %s\n", address_string);

    int port = ntohs(client_addr.sin_port);
    printf("Client port: %d\n", port);

    if (port >= PORT_RANGE) {
        printf("Client port is in the range of [%d, %d]\n", PORT_RANGE);
    } else {
        printf("Client port is not in the range of [%d, %d]\n", PORT_RANGE);
    }

    close(client_sock);
    close(sock);

    return 0;
}