//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define MAX_SIZE 65535

typedef struct packet {
    char data[MAX_SIZE];
    int size;
} packet_t;

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sock == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(80);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    while (1) {
        packet_t packet;
        memset(&packet, 0, sizeof(packet));

        if (recvfrom(sock, packet.data, MAX_SIZE, 0, NULL, NULL) == -1) {
            perror("recvfrom");
            exit(EXIT_FAILURE);
        }

        int i;
        for (i = 0; i < packet.size; i++) {
            if (packet.data[i] == 'Q') {
                printf("Quality of Service (QoS) detected.\n");
            }
        }
    }

    close(sock);
    return 0;
}