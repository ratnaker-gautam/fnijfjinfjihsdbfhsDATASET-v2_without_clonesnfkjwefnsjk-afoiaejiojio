//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <net/if.h>


int main(void)
{
    unsigned char sendBuf[4096];
    unsigned char recvBuf[4096];
    int sockfd, recvlen;
    struct sockaddr_in sa, sa_local;
    struct ifreq ifr;
    static char *ifname = "eth0";

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) == -1)
    {
        perror("socket");
        exit(1);
    }

    memset(&sa, 0, sizeof(sa));
    sa.sin_family = AF_INET;
    sa.sin_port = htons(80);
    sa.sin_addr.s_addr = inet_addr("192.168.0.1");

    if (bind(sockfd, (struct sockaddr *) &sa_local, sizeof(sa_local)) == -1)
    {
        perror("bind");
        exit(1);
    }

    if (ioctl(sockfd, SIOCGIFHWADDR, &ifr) == -1)
    {
        perror("ioctl");
        exit(1);
    }

    if (sendto(sockfd, sendBuf, sizeof(sendBuf), 0, (struct sockaddr *) &sa, sizeof(sa)) == -1)
    {
        perror("sendto");
        exit(1);
    }

    if ((recvlen = recvfrom(sockfd, recvBuf, sizeof(recvBuf), 0, (struct sockaddr *) &sa, (socklen_t *) sizeof(sa))) == -1)
    {
        perror("recvfrom");
        exit(1);
    }

    printf("Received %d bytes from %s\n", recvlen, inet_ntoa(sa.sin_addr));

    close(sockfd);
    return 0;
}