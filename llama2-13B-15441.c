//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT_RANGE 22000 - 32000
#define IP_ADDR "192.168.1.100"

struct port_stats {
    int num_ports;
    int most_common_port;
    int distribution[10];
};

int main() {
    struct port_stats stats;
    socklen_t len = sizeof(struct sockaddr_in);
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;

    // Initialize statistics
    stats.num_ports = 0;
    stats.most_common_port = 0;
    for (int i = 0; i < 10; i++) {
        stats.distribution[i] = 0;
    }

    // Scan ports
    for (int port = PORT_RANGE; port >= 0; port -= 10) {
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        server_addr.sin_addr.s_addr = inet_addr(IP_ADDR);

        // Connect to port
        if (connect(sock, (struct sockaddr *)&server_addr, len) == 0) {
            stats.num_ports++;
            stats.distribution[port]++;
            if (port == stats.most_common_port) {
                stats.most_common_port = port;
            }
        }
    }

    // Print statistics
    printf("Port scan results for %s\n", IP_ADDR);
    printf("------------------------\n");
    printf("Total open ports: %d\n", stats.num_ports);
    printf("Most common open port: %d\n", stats.most_common_port);
    for (int i = 0; i < 10; i++) {
        printf("%d: %d\n", i * 10, stats.distribution[i]);
    }

    close(sock);
    return 0;
}