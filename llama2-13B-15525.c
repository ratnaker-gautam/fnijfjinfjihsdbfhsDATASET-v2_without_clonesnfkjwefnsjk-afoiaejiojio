//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

void scan_ports(int start, int end) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(0),
        .sin_addr.s_addr = INADDR_ANY
    };
    int i, j;

    for (i = start; i <= end; i++) {
        int client_addr = INADDR_ANY;
        struct sockaddr_in client_addr_struct = {
            .sin_family = AF_INET,
            .sin_port = htons(i),
            .sin_addr.s_addr = client_addr
        };

        // Create a socket and bind it to a specific address and port
        sock = socket(AF_INET, SOCK_STREAM, 0);
        bind(sock, (struct sockaddr *)&client_addr_struct, sizeof(client_addr_struct));

        // Listen for incoming connections
        listen(sock, 3);

        // Accept an incoming connection and print the client IP and port
        socklen_t client_len = sizeof(struct sockaddr_in);
        int client_sock = accept(sock, (struct sockaddr *)&server_addr, &client_len);

        // Get the client IP and port
        getsockname(client_sock, (struct sockaddr *)&client_addr_struct, &client_len);
        printf("Client IP: %s\n", inet_ntoa(client_addr_struct.sin_addr));
        printf("Client Port: %d\n", ntohs(client_addr_struct.sin_port));

        // Close the socket
        close(client_sock);
    }

    close(sock);
}

int main() {
    int start_port = 1024;
    int end_port = 65535;

    scan_ports(start_port, end_port);

    return 0;
}