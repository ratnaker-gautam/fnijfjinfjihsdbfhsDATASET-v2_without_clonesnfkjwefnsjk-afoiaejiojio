//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUF_SIZE 1024
#define PORT "80"

void die(const char *s)
{
        perror(s);
        exit(EXIT_FAILURE);
}

int main(int argc, char *argv[])
{
        int sockfd, newsockfd, clilen;
        struct sockaddr_in serv_addr, cli_addr;
        char buf[BUF_SIZE];

        if (argc!= 3)
        {
                fprintf(stderr, "Usage: %s <IP Address> <Port Number>\n", argv[0]);
                exit(EXIT_FAILURE);
        }

        if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
        {
                die("socket failed");
        }

        bzero(&serv_addr, sizeof(serv_addr));
        serv_addr.sin_family = AF_INET;
        inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);
        serv_addr.sin_port = htons(atoi(PORT));

        if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        {
                die("connect failed");
        }

        while (1)
        {
                memset(buf, 0, BUF_SIZE);
                if ((recv(sockfd, buf, BUF_SIZE, 0)) < 0)
                {
                        die("recv failed");
                }

                printf("Received: %s\n", buf);
        }

        close(sockfd);
        return 0;
}