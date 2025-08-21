//Falcon2-11B DATASET v1.0 Category: Port Scanner ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_NUM 100

int main()
{
    int sockfd, portnum, n, addrlen;
    struct sockaddr_in serv_addr;
    char buffer[100];
    char host[100];
    int i;

    printf("Port Scanner\n");
    printf("Scanning port 1 to %d\n", PORT_NUM);

    for (i = 1; i <= PORT_NUM; i++) {
        printf("Testing port %d\n", i);

        sockfd = socket(AF_INET, SOCK_STREAM, 0);
        if (sockfd < 0) {
            printf("Socket creation failed\n");
            continue;
        }

        memset((char *)&serv_addr, 0, sizeof(serv_addr));
        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(i);
        inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

        if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
            printf("Connection failed\n");
            continue;
        }

        printf("Port %d is open\n", i);

        n = read(sockfd, buffer, sizeof(buffer));
        printf("Received %d bytes from port %d\n", n, i);

        close(sockfd);
    }

    return 0;
}