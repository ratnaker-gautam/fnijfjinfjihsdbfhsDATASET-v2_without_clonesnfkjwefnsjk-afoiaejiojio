//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <sys/time.h>
#include <time.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(80);
    addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    while (1) {
        char buffer[BUFFER_SIZE];
        int bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        struct tcphdr *tcp_header = (struct tcphdr *)buffer;
        uint32_t seq = ntohl(tcp_header->seq);
        uint32_t ack = ntohl(tcp_header->ack_seq);
        uint16_t window = ntohs(tcp_header->window);
        uint16_t checksum = ntohs(tcp_header->check);

        printf("Seq: %u, Ack: %u, Window: %u, Checksum: %u\n", seq, ack, window, checksum);
    }

    close(sock);
    return 0;
}