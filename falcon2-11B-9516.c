//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: inquisitive
#include <stdio.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

int main() {
    struct sockaddr_in server;
    struct hostent* serverHost;
    int sockfd, portno, len, i, n;
    char buffer[1024];
    unsigned int packetSize;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sockfd < 0) {
        printf("Error in socket creation\n");
        return -1;
    }

    portno = htons(1234);

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_port = portno;

    bzero(&(server.sin_zero),8);

    if (bind(sockfd,(struct sockaddr *)&server,sizeof(server)) < 0) {
        printf("Error in binding socket\n");
        return -1;
    }

    for(;;) {
        n = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&server, &len);

        if (n < 0) {
            printf("Error in receiving packet\n");
            continue;
        }

        packetSize = ntohs(*((unsigned short *)buffer));

        for(i = 0; i < packetSize; i++) {
            printf("%02x ", buffer[i]);
        }
        printf("\n");
    }

    close(sockfd);
    return 0;
}