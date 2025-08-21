//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PACKETS 100
#define MAX_PACKET_SIZE 1500

void print_packet(unsigned char *packet, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%02X ", packet[i]);
    }
    printf("\n");
}

void get_packet(int sockfd, unsigned char *packet, int size) {
    int n;
    n = recv(sockfd, packet, size, 0);
    if (n < 0) {
        printf("Error receiving packet\n");
    }
    else {
        print_packet(packet, n);
    }
}

int main() {
    int sockfd, n;
    unsigned char packet[MAX_PACKET_SIZE];
    int size;

    if ((sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_IP)) < 0) {
        printf("Error opening socket\n");
        return 1;
    }

    if ((size = sizeof(struct sockaddr_in))!= sizeof(struct sockaddr)) {
        printf("Error setting socket address\n");
        return 1;
    }

    memset(&packet, 0, sizeof(packet));

    if (bind(sockfd, (struct sockaddr *)&packet, size) < 0) {
        printf("Error binding socket\n");
        return 1;
    }

    if (listen(sockfd, 10) < 0) {
        printf("Error listening on socket\n");
        return 1;
    }

    while (1) {
        if ((n = accept(sockfd, (struct sockaddr *)&packet, &size)) < 0) {
            printf("Error accepting connection\n");
            return 1;
        }

        printf("New connection established\n");

        while (1) {
            get_packet(sockfd, packet, MAX_PACKET_SIZE);
            if (n < 0) {
                printf("Error receiving packet\n");
                return 1;
            }
            else {
                printf("Received packet: ");
                print_packet(packet, n);
                printf("\n");
            }
        }
    }

    return 0;
}