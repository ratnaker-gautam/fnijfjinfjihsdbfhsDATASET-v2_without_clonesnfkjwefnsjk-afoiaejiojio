//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <time.h>

#define BUFFER_SIZE 1024

struct packet {
    char data[BUFFER_SIZE];
    time_t timestamp;
};

void process_packet(const struct packet *packet) {
    printf("Received packet: %s\n", packet->data);
}

int main() {
    int sock = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);

    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(12345);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    printf("Listening for packets...\n");

    while (1) {
        struct packet packet;
        memset(&packet, 0, sizeof(packet));

        int bytes_received = recv(sock, packet.data, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            continue;
        }

        packet.timestamp = time(NULL);
        process_packet(&packet);
    }

    close(sock);
    return 0;
}