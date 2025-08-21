//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT_RANGE_START 1
#define PORT_RANGE_END 65535
#define MAX_CONNECTIONS 100

struct port_scan_result {
    int port;
    int state; // 0 for closed, 1 for open
};

struct port_scan_result scan_port(char *ip_address, int port) {
    struct port_scan_result result;
    result.port = port;
    result.state = 0;

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        return result;
    }

    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);
    if (inet_pton(AF_INET, ip_address, &servaddr.sin_addr) <= 0) {
        perror("Error converting IP address");
        close(sockfd);
        return result;
    }

    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == 0) {
        result.state = 1;
    }

    close(sockfd);
    return result;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        return 1;
    }

    char *ip_address = argv[1];

    printf("Scanning ports on %s...\n", ip_address);

    pthread_t threads[MAX_CONNECTIONS];
    struct port_scan_result results[PORT_RANGE_END - PORT_RANGE_START + 1];

    for (int port = PORT_RANGE_START; port <= PORT_RANGE_END; port++) {
        results[port - PORT_RANGE_START] = scan_port(ip_address, port);
    }

    for (int port = PORT_RANGE_START; port <= PORT_RANGE_END; port++) {
        printf("Port %d: %s\n", port, results[port - PORT_RANGE_START].state == 1 ? "open" : "closed");
    }

    return 0;
}