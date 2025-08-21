//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOST_LENGTH 100

struct host_info {
    int port;
    char host[MAX_HOST_LENGTH];
};

void print_help() {
    printf("Usage: %s <host> <port_range>\n", __func__);
    printf("Example: %s google.com 1-65535\n", __func__);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        print_help();
        return 1;
    }

    struct host_info *host_info = (struct host_info *) malloc(sizeof(struct host_info));
    host_info->port = atoi(argv[2]);
    strncpy(host_info->host, argv[1], MAX_HOST_LENGTH);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 1;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(host_info->port);
    inet_pton(AF_INET, host_info->host, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        return 1;
    }

    printf("Connected to %s on port %d\n", host_info->host, host_info->port);

    // Recursive port scanner
    scan_ports(sock, host_info->port, host_info->host);

    close(sock);
    free(host_info);
    return 0;
}

void scan_ports(int sock, int start_port, char *host) {
    int end_port = start_port + PORT_RANGE - 1;
    for (int i = start_port; i <= end_port; i++) {
        struct sockaddr_in client_addr;
        client_addr.sin_family = AF_INET;
        client_addr.sin_port = htons(i);
        inet_pton(AF_INET, host, &client_addr.sin_addr);

        int client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("socket() failed");
            continue;
        }

        if (connect(client_sock, (struct sockaddr *) &client_addr, sizeof(client_addr)) < 0) {
            perror("connect() failed");
            close(client_sock);
            continue;
        }

        printf("Port %d open on %s\n", i, host);

        // Recursive call to scan more ports
        scan_ports(client_sock, start_port, host);

        close(client_sock);
    }
}