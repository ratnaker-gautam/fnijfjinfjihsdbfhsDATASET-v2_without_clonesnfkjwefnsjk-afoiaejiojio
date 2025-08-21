//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

void scan_ports(int sock, char *ip, int start, int end) {
    int i;
    struct sockaddr_in server;
    socklen_t len = sizeof(server);
    char buffer[256];

    for (i = start; i <= end; i++) {
        server.sin_family = AF_INET;
        server.sin_port = htons(i);
        server.sin_addr.s_addr = inet_addr(ip);

        if (connect(sock, (struct sockaddr *)&server, len) == 0) {
            printf("Port %d is open on %s\n", i, ip);
            close(sock);
        } else {
            printf("Port %d is closed on %s\n", i, ip);
        }

        if (i == end) {
            return;
        }

        // Recursively scan the next range of ports
        scan_ports(sock, ip, start, i + 1);
    }
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    char *ip = "192.168.1.1"; // Replace with the IP address you want to scan
    int start = 1024;
    int end = 65535;

    scan_ports(sock, ip, start, end);

    close(sock);
    return 0;
}