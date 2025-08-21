//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <IP address or hostname>\n", argv[0]);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 2;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // default port 80
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    int port_range_start = 1;
    int port_range_end = PORT_RANGE;
    for (int port = port_range_start; port < port_range_end; port++) {
        struct sockaddr_in client_addr;
        client_addr.sin_family = AF_INET;
        client_addr.sin_port = htons(port);
        inet_pton(AF_INET, "0.0.0.0", &client_addr.sin_addr);

        int connect_result = connect(sock, (struct sockaddr *)&client_addr, sizeof(client_addr));
        if (connect_result < 0) {
            perror("connect() failed");
            continue;
        }

        char buffer[1024];
        int recv_result = recv(sock, buffer, 1024, 0);
        if (recv_result < 0) {
            perror("recv() failed");
            close(sock);
            continue;
        }

        printf("Port %d is open on %s\n", port, inet_ntoa(client_addr.sin_addr));

        close(sock);
    }

    return 0;
}