//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define PORT 5005
#define MAX_PACKET_SIZE 1024

void handlePacket(char* data, int len) {
    printf("Received packet: %s\n", data);
    printf("Length: %d\n", len);
}

int main(int argc, char* argv[]) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char buffer[MAX_PACKET_SIZE];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <host>\n", argv[0]);
        exit(1);
    }

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket failed");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
    serv_addr.sin_port = htons(PORT);

    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    while (1) {
        n = recv(sockfd, buffer, MAX_PACKET_SIZE, 0);
        if (n < 0) {
            perror("recv failed");
            exit(1);
        }

        handlePacket(buffer, n);
    }

    return 0;
}