//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

int main(int argc, char **argv)
{
    int sockfd;
    struct sockaddr_in server_addr;
    char *ip_addr = "127.0.0.1";
    int port = 8080;
    char buffer[1024];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        printf("Error creating socket\n");
        exit(1);
    }

    bzero(&server_addr, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, ip_addr, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        printf("Error connecting to server\n");
        exit(1);
    }

    while (1)
    {
        bzero(buffer, sizeof(buffer));
        n = read(sockfd, buffer, sizeof(buffer));

        if (n <= 0)
        {
            printf("Connection closed by server\n");
            exit(1);
        }

        printf("Received data: %s\n", buffer);
    }

    close(sockfd);

    return 0;
}