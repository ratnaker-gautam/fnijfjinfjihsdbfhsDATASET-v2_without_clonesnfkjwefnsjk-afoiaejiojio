//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <netdb.h>

#define BUFFER_SIZE 2048
#define TRUE 1
#define FALSE 0

struct packet_info {
    int src_port;
    int dst_port;
    int protocol;
    int packet_size;
    int tcp_flag;
};

void print_packet_info(struct packet_info packet) {
    printf("Source Port: %d\n", packet.src_port);
    printf("Destination Port: %d\n", packet.dst_port);
    printf("Protocol: %d\n", packet.protocol);
    printf("Packet Size: %d\n", packet.packet_size);
    printf("TCP Flag: %d\n", packet.tcp_flag);
}

int main(int argc, char *argv[]) {
    int sock = -1;
    struct sockaddr_in server_addr;
    int opt = TRUE;
    char buffer[BUFFER_SIZE];
    struct packet_info packet;

    sock = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(1234);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    while (opt) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            printf("Error receiving packet\n");
            exit(1);
        }

        packet.src_port = *(unsigned short *)&buffer[0];
        packet.dst_port = *(unsigned short *)&buffer[2];
        packet.protocol = *(unsigned char *)&buffer[4];
        packet.packet_size = bytes_received;
        packet.tcp_flag = *(unsigned char *)&buffer[9];

        print_packet_info(packet);
    }

    close(sock);
    return 0;
}