//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

#define MAX_PORT_NUMBERS 65535
#define BUFFER_SIZE 1024

int main(int argc, char *argv[])
{
    int sockfd, retval, port;
    struct sockaddr_in server_addr;
    char *ip_addr;
    char buffer[BUFFER_SIZE];
    char *result;
    struct hostent *host_info;
    int i;

    if (argc!= 2)
    {
        printf("Usage:./portscanner <IP address>\n");
        exit(0);
    }

    ip_addr = argv[1];
    host_info = gethostbyname(ip_addr);

    if (host_info == NULL)
    {
        printf("Error: Invalid IP address\n");
        exit(0);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1)
    {
        printf("Error: Socket creation failed\n");
        exit(0);
    }

    for (i = 1; i <= MAX_PORT_NUMBERS; i++)
    {
        port = i;
        memset(&server_addr, 0, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = inet_addr(ip_addr);
        server_addr.sin_port = htons(port);

        retval = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

        if (retval == 0)
        {
            printf("Port %d is open\n", port);
        }
        else
        {
            printf("Port %d is closed\n", port);
        }
    }

    close(sockfd);
    return 0;
}