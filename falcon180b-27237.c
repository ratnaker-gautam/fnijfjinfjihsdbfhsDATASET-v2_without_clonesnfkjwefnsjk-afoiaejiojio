//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>

#define BUFFER_SIZE 1024

void print_packet_info(const char *packet, int length) {
    printf("Packet length: %d\n", length);
    printf("Packet contents:\n");
    for (int i = 0; i < length; i++) {
        printf("%02X ", packet[i]);
        if ((i + 1) % 16 == 0) {
            printf("\n");
        }
    }
    printf("\n");
}

int main() {
    int fd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    fd = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (fd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(0);

    if (bind(fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    while (1) {
        int length = recv(fd, buffer, BUFFER_SIZE, 0);
        if (length <= 0) {
            printf("Error receiving packet\n");
            exit(1);
        }

        print_packet_info(buffer, length);
    }

    close(fd);
    return 0;
}