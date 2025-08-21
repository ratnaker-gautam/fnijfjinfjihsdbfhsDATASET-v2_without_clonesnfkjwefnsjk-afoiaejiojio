//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: invasive
#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

void displayPacket(const char *packet, int packetSize) {
    printf("Packet Size: %d\n", packetSize);
    printf("Packet Data:\n");
    for (int i = 0; i < packetSize; i++) {
        printf("%02X ", packet[i]);
        if ((i + 1) % 16 == 0) {
            printf("\n");
        }
    }
    printf("\n");
}

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[2048];

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(9000);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    printf("Waiting for packets...\n");
    while (1) {
        n = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&cli_addr, &n);
        if (n < 0) {
            perror("ERROR receiving packet");
            continue;
        }

        displayPacket(buffer, n);
    }

    return 0;
}