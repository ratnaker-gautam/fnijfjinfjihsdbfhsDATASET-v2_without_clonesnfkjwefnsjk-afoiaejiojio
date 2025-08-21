//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: innovative
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

int main(int argc, char *argv[])
{
    int sockfd, n;
    struct sockaddr_in serv_addr;
    struct iphdr *iph;
    char buffer[1024];
    int payload_size;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        return 1;
    }

    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_IP);
    if (sockfd < 0) {
        fprintf(stderr, "Failed to create socket\n");
        return 1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);
    serv_addr.sin_port = htons(0);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        fprintf(stderr, "Failed to bind socket\n");
        return 1;
    }

    while (1) {
        n = recvfrom(sockfd, buffer, sizeof(buffer), 0, NULL, NULL);
        if (n < 0) {
            fprintf(stderr, "Failed to receive data\n");
            return 1;
        }

        iph = (struct iphdr *)buffer;
        payload_size = iph->tot_len - sizeof(*iph);
        printf("IP packet: src %d.%d.%d.%d, dst %d.%d.%d.%d, len %d\n",
                 ntohl(iph->saddr), ntohl(iph->daddr), iph->ttl,
                 ntohs(iph->id), ntohl(iph->saddr), ntohl(iph->daddr),
                 ntohs(iph->id), payload_size);
        printf("Payload: ");
        for (int i = 0; i < payload_size; i++) {
            printf("%02X ", buffer[i]);
        }
        printf("\n");
    }

    return 0;
}