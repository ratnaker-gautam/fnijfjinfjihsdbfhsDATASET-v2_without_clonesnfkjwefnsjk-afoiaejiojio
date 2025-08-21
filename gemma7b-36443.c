//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>

#define SERVER_PORT 8080

int main()
{
    int sockfd, n, i, srvr_fd;
    struct sockaddr_in srvr_addr;
    char buf[1024];

    srvr_addr.sin_family = AF_INET;
    srvr_addr.sin_port = htons(SERVER_PORT);
    srvr_addr.sin_addr.s_addr = inet_addr("192.168.1.1");

    sockfd = socket(AF_INET, SOCK_STREAM, htons(IPPROTO_TCP));
    if (sockfd < 0)
    {
        perror("Socket error");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&srvr_addr, sizeof(srvr_addr)) < 0)
    {
        perror("Connection error");
        exit(1);
    }

    n = write(sockfd, "PING!", 5);
    if (n < 0)
    {
        perror("Write error");
        exit(1);
    }

    n = read(sockfd, buf, 1024);
    if (n < 0)
    {
        perror("Read error");
        exit(1);
    }

    printf("Received: %s\n", buf);

    close(sockfd);

    return 0;
}