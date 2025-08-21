//Code Llama-13B DATASET v1.0 Category: Port Scanner ; Style: future-proof
/*
 * Future-proof C port scanner example program
 *
 * Uses modern C features such as designated initializers, compound literals,
 * and `_Generic` keyword to write a port scanner that is easy to read and
 * write.
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE_MIN 1024
#define PORT_RANGE_MAX 49151

// Function to scan a port
int scan_port(const char *ip_addr, int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket()");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(port),
        .sin_addr.s_addr = inet_addr(ip_addr)
    };

    int ret = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret == -1) {
        printf("Port %d is closed\n", port);
    } else {
        printf("Port %d is open\n", port);
    }

    close(sock);
    return ret;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <ip_addr>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *ip_addr = argv[1];

    for (int port = PORT_RANGE_MIN; port <= PORT_RANGE_MAX; port++) {
        scan_port(ip_addr, port);
    }

    return 0;
}