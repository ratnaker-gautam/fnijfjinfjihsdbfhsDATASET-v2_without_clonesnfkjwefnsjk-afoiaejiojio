//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage:./ping <IP address>\n");
        exit(1);
    }

    char *ip_address = argv[1];
    struct in_addr target_ip;

    if (inet_pton(AF_INET, ip_address, &target_ip) <= 0) {
        printf("Invalid IP address.\n");
        exit(1);
    }

    int sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sock == -1) {
        printf("Error creating socket.\n");
        exit(1);
    }

    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    struct sockaddr_in dest_addr;
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_addr.s_addr = target_ip.s_addr;
    dest_addr.sin_port = 0;

    while (1) {
        sendto(sock, "ping", strlen("ping"), 0, (struct sockaddr *)&dest_addr, sizeof(dest_addr));

        int bytes_received = recvfrom(sock, buffer, BUFFER_SIZE, 0, NULL, NULL);
        if (bytes_received <= 0) {
            printf("No response from %s.\n", ip_address);
            break;
        }

        if (buffer[0] == 'p' && buffer[1] == 'i' && buffer[2] == 'n' && buffer[3] == 'g') {
            printf("Ping response received from %s.\n", ip_address);
            break;
        }
    }

    close(sock);
    return 0;
}