//Code Llama-13B DATASET v1.0 Category: Port Scanner ; Style: expert-level
// Port scanner program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT_RANGE 1000
#define BUFFER_SIZE 1024

void scan_port(const char *ip, int port) {
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, ip, &server_addr.sin_addr);

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return;
    }

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        close(sock);
        return;
    }

    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    int n = read(sock, buffer, BUFFER_SIZE);
    if (n < 0) {
        perror("read");
        close(sock);
        return;
    }

    printf("Port %d is open: %s\n", port, buffer);
    close(sock);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <ip address>\n", argv[0]);
        return 1;
    }

    const char *ip = argv[1];
    for (int port = 1; port <= PORT_RANGE; port++) {
        scan_port(ip, port);
    }

    return 0;
}