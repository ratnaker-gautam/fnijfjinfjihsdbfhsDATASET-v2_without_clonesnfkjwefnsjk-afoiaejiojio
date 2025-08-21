//GPT-4o-mini DATASET v1.0 Category: Network Packet Monitoring ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/udp.h>
#include <netinet/tcp.h>
#include <net/ethernet.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>

#define BUFFER_SIZE 65536  // Maximum byte size of the packet buffer
#define ETH_HDRLEN 14     // Ethernet header length

void print_ip_header(unsigned char *buffer, int size) {
    struct iphdr *ip = (struct iphdr*)(buffer + ETH_HDRLEN);
    struct sockaddr_in source, dest;
    memset(&source, 0, sizeof(source));
    memset(&dest, 0, sizeof(dest));
    
    source.sin_addr.s_addr = ip->saddr;
    dest.sin_addr.s_addr = ip->daddr;

    printf("IP Header:\n");
    printf("Source IP: %s\n", inet_ntoa(source.sin_addr));
    printf("Destination IP: %s\n", inet_ntoa(dest.sin_addr));
    printf("Protocol: %d\n", (unsigned int)ip->protocol);
    printf("TTL: %d\n", (unsigned int)ip->ttl);
}

void print_udp_header(unsigned char *buffer, int size) {
    struct iphdr *ip = (struct iphdr*)(buffer + ETH_HDRLEN);
    unsigned short ip_header_length = ip->ihl * 4;
    struct udphdr *udp = (struct udphdr*)(buffer + ETH_HDRLEN + ip_header_length);
    
    printf("UDP Header:\n");
    printf("Source Port: %d\n", ntohs(udp->source));
    printf("Destination Port: %d\n", ntohs(udp->dest));
    printf("UDP Length: %d\n", ntohs(udp->len));
}

void process_packet(unsigned char *buffer, int size) {
    struct ethhdr *eth = (struct ethhdr *)buffer;

    printf("\nCaptured Packet:\n");
    switch(ntohs(eth->h_proto)) {
        case 0x0800:  // IP Protocol
            print_ip_header(buffer, size);
            if (buffer[ETH_HDRLEN + 9] == 17) {  // Check for UDP Protocol
                print_udp_header(buffer, size);
            }
            break;
        default:
            printf("Non-IP Packet\n");
            break;
    }
}

int main(int argc, char *argv[]) {
    int sock_raw;
    struct sockaddr saddr;
    int saddr_len = sizeof(saddr);
    unsigned char *buffer = (unsigned char *)malloc(BUFFER_SIZE);
    
    if (buffer == NULL) {
        perror("Buffer allocation error");
        return 1;
    }

    if ((sock_raw = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL))) < 0) {
        perror("Socket creation error");
        free(buffer);
        return 1;
    }

    printf("Listening on the socket for incoming packets...\n");

    while (1) {
        int data_size = recvfrom(sock_raw, buffer, BUFFER_SIZE, 0, &saddr, (socklen_t*)&saddr_len);
        if (data_size < 0) {
            perror("Recvfrom error");
            free(buffer);
            return 1;
        }
        process_packet(buffer, data_size);
    }

    close(sock_raw);
    free(buffer);
    return 0;
}