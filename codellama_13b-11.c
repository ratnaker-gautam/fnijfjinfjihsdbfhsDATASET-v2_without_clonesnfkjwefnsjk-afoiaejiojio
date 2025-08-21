//Code Llama-13B DATASET v1.0 Category: Network Packet Monitoring ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>

#define BUFFER_SIZE 1500

int main(int argc, char *argv[]) {
    int sock, packet_length, i;
    struct sockaddr_in source_address, destination_address;
    char buffer[BUFFER_SIZE];

    // Create a raw socket to capture the packets
    if ((sock = socket(AF_INET, SOCK_RAW, IPPROTO_RAW)) < 0) {
        perror("socket() failed");
        exit(1);
    }

    // Set the IP header included in the capture to 1
    if (setsockopt(sock, IPPROTO_IP, IP_HDRINCL, (char *)&i, sizeof(int)) < 0) {
        perror("setsockopt() failed");
        exit(1);
    }

    // Bind the socket to the interface to capture the packets
    memset((char *)&source_address, 0, sizeof(source_address));
    source_address.sin_family = AF_INET;
    source_address.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(sock, (struct sockaddr *)&source_address, sizeof(source_address)) < 0) {
        perror("bind() failed");
        exit(1);
    }

    // Capture the packets
    while (1) {
        packet_length = recvfrom(sock, buffer, BUFFER_SIZE, 0, (struct sockaddr *)&source_address, (socklen_t *)&i);
        if (packet_length < 0) {
            perror("recvfrom() failed");
            exit(1);
        }

        // Parse the IP header to get the source and destination addresses
        struct ip *ip_header = (struct ip *)buffer;
        struct in_addr source_ip = ip_header->ip_src;
        struct in_addr destination_ip = ip_header->ip_dst;

        // Print the source and destination addresses
        printf("Source IP: %s\n", inet_ntoa(source_ip));
        printf("Destination IP: %s\n", inet_ntoa(destination_ip));

        // Check if the packet is a TCP or UDP packet
        if (ip_header->ip_p == IPPROTO_TCP) {
            printf("TCP Packet\n");
        } else if (ip_header->ip_p == IPPROTO_UDP) {
            printf("UDP Packet\n");
        }

        // Print the protocol number
        printf("Protocol Number: %d\n", ip_header->ip_p);
    }

    close(sock);
    return 0;
}