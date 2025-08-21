//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <time.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_DATA_LENGTH 1024
#define BUFFER_SIZE 1024
#define PING_INTERVAL 1 // in seconds
#define PING_COUNT 5

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage:./ping_test <IP address>\n");
        return -1;
    }

    char *ip_address = argv[1];
    struct in_addr target_ip;
    if (inet_pton(AF_INET, ip_address, &target_ip) <= 0) {
        printf("Invalid IP address\n");
        return -1;
    }

    int sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sock == -1) {
        printf("Error creating socket\n");
        return -1;
    }

    struct sockaddr_in target_addr;
    memset(&target_addr, 0, sizeof(target_addr));
    target_addr.sin_family = AF_INET;
    target_addr.sin_addr.s_addr = target_ip.s_addr;

    char buffer[BUFFER_SIZE];
    for (int i = 0; i < PING_COUNT; i++) {
        sendto(sock, "PING", strlen("PING"), 0, (struct sockaddr *)&target_addr, sizeof(target_addr));
        int bytes_received = recvfrom(sock, buffer, BUFFER_SIZE, 0, NULL, NULL);
        if (bytes_received > 0) {
            printf("Ping %d: Received %d bytes\n", i+1, bytes_received);
        } else {
            printf("Ping %d: No response\n", i+1);
        }
        usleep(PING_INTERVAL * 1000 * 1000); // sleep for 1 second
    }

    close(sock);
    return 0;
}