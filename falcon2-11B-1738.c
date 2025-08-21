//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_PACKET_SIZE 1000

int main(int argc, char *argv[]) {
    struct sockaddr_in server_addr;
    int sockfd, bytes_read, addr_len;
    char packet[MAX_PACKET_SIZE];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <server-ip>\n", argv[0]);
        return 1;
    }

    memset((char *)&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // Default HTTP port
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        return 1;
    }

    printf("Connected to %s:%d\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

    while (1) {
        bytes_read = read(sockfd, packet, MAX_PACKET_SIZE);
        if (bytes_read <= 0) {
            if (bytes_read == 0)
                break; // Connection closed
            else
                perror("Read failed");
        }
        printf("Received packet: %s\n", packet);
    }

    close(sockfd);
    return 0;
}