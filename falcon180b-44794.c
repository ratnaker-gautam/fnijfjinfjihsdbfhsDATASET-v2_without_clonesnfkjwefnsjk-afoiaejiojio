//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 5000
#define SERVER_IP "127.0.0.1"
#define PACKET_SIZE 1000
#define PACKET_COUNT 10
#define LOOP_DELAY 1000

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int bytes_received;
    int i;
    int j;
    int packet_loss = 0;
    int total_packets = 0;
    int loop_count = 0;

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    while (true) {
        for (i = 0; i < PACKET_COUNT; i++) {
            total_packets++;
            bytes_received = sendto(sock, "PING", strlen("PING"), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));
            if (bytes_received == -1) {
                packet_loss++;
            }
        }

        usleep(LOOP_DELAY);

        for (j = 0; j < PACKET_COUNT; j++) {
            memset(buffer, 0, BUFFER_SIZE);
            bytes_received = recvfrom(sock, buffer, BUFFER_SIZE, 0, NULL, NULL);
            if (bytes_received > 0) {
                if (strncmp(buffer, "PONG", 4) == 0) {
                    total_packets++;
                }
            }
        }

        loop_count++;
        if (loop_count == 10) {
            printf("Packet loss: %d%%\n", (packet_loss * 100) / total_packets);
            loop_count = 0;
            packet_loss = 0;
            total_packets = 0;
        }
    }

    close(sock);
    return 0;
}