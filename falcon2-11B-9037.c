//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: ultraprecise
#include <stdio.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/tcp.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[])
{
    struct sockaddr_in addr;
    int sockfd;
    char buffer[BUF_SIZE];
    char hostname[NI_MAXHOST];
    int result;

    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0)
    {
        perror("socket");
        exit(1);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(argv[1]);
    addr.sin_port = htons(0);

    result = getnameinfo((struct sockaddr *)&addr, sizeof(addr), hostname, NI_MAXHOST, NULL, 0, 0);
    if (result!= 0)
    {
        fprintf(stderr, "getnameinfo() failed: %s\n", gai_strerror(result));
        exit(1);
    }

    printf("Connected to %s\n", hostname);

    while (1)
    {
        if (recvfrom(sockfd, buffer, BUF_SIZE, 0, NULL, NULL) < 0)
        {
            perror("recvfrom");
            break;
        }

        printf("Received: %s\n", buffer);
    }

    return 0;
}