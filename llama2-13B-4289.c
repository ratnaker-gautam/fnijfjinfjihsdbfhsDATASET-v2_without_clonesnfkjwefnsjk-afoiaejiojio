//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void) {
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

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }

    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    int len = recv(client_sock, buffer, 1024, 0);
    if (len < 0) {
        perror("receive failed");
        exit(EXIT_FAILURE);
    }

    char *ip = buffer;
    int port = atoi(ip);
    if (port < 0 || port > PORT_RANGE) {
        printf("Invalid port %d\n", port);
        exit(EXIT_FAILURE);
    }

    printf("Client connected from IP %s and port %d\n", ip, port);

    // Recursive port scanning
    if (port == 0) {
        scan_ports(client_sock, port, ip);
    } else {
        int next_port = port + 1;
        scan_ports(client_sock, next_port, ip);
    }

    close(client_sock);
    return 0;
}

void scan_ports(int sock, int port, char *ip) {
    struct sockaddr_in client_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(port),
        .sin_addr.s_addr = inet_addr(ip)
    };

    if (connect(sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    int len = recv(sock, buffer, 1024, 0);
    if (len < 0) {
        perror("receive failed");
        exit(EXIT_FAILURE);
    }

    char *port_str = buffer;
    int next_port = atoi(port_str);
    if (next_port < 0 || next_port > PORT_RANGE) {
        printf("Invalid port %d\n", next_port);
        exit(EXIT_FAILURE);
    }

    printf("Port %d open on IP %s\n", next_port, ip);

    // Recursive call to scan next port
    scan_ports(sock, next_port, ip);

    close(sock);
}