//Gemma-7B DATASET v1.0 Category: Port Scanner ; Style: configurable
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

#define PORT_START 1
#define PORT_END 65535

#define HOST_NAME "localhost"

int main()
{
    int sockfd, port, err, host_len;
    struct sockaddr_in serv_addr;
    char buf[1024];

    printf("Starting Port Scanner...\n");

    for (port = PORT_START; port <= PORT_END; port++)
    {
        sockfd = socket(AF_INET, SOCK_STREAM, htons(port));

        if (sockfd < 0)
        {
            perror("Error creating socket");
            continue;
        }

        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(port);
        serv_addr.sin_addr.s_addr = inet_addr(HOST_NAME);

        if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        {
            perror("Error connecting to port");
            close(sockfd);
            continue;
        }

        printf("Port %d is open.\n", port);

        // Send and receive data
        write(sockfd, "Hello, world!", 13);
        read(sockfd, buf, 1024);

        printf("Received: %s\n", buf);

        close(sockfd);
    }

    return 0;
}