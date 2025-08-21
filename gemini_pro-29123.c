//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_START 1
#define PORT_END 65535
#define MAX_PORTS 100

// Function to check if a port is open
int is_port_open(const char *ip, int port) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(ip);
    addr.sin_port = htons(port);

    int result = connect(sockfd, (struct sockaddr *)&addr, sizeof(addr));
    if (result < 0) {
        close(sockfd);
        return 0;
    }

    close(sockfd);
    return 1;
}

// Function to scan a range of ports
void scan_ports(const char *ip, int start_port, int end_port) {
    int open_ports[MAX_PORTS];
    int num_open_ports = 0;

    for (int port = start_port; port <= end_port; port++) {
        if (is_port_open(ip, port)) {
            open_ports[num_open_ports++] = port;
        }
    }

    printf("Open ports on %s:\n", ip);
    for (int i = 0; i < num_open_ports; i++) {
        printf("%d\n", open_ports[i]);
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <ip address>\n", argv[0]);
        return 1;
    }

    const char *ip = argv[1];
    scan_ports(ip, PORT_START, PORT_END);

    return 0;
}