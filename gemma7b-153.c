//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: enthusiastic
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

int main()
{
    int sockfd, port, n, status;
    char host[256], buf[1024];

    printf("Let's ping a host, shall we?\n");
    scanf("Enter the host name: ", host);
    printf("Enter the port number (default is 53): ", &port);
    scanf("Port number: ", &port);

    sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        return 1;
    }

    struct sockaddr_in srv_addr;
    srv_addr.sin_family = AF_INET;
    srv_addr.sin_port = htons(port);
    srv_addr.sin_addr.s_addr = inet_addr(host);

    if (connect(sockfd, (struct sockaddr *)&srv_addr, sizeof(srv_addr)) < 0)
    {
        perror("Error connecting to server");
        return 1;
    }

    n = write(sockfd, "Ping!", 5);
    if (n < 0)
    {
        perror("Error sending data");
        return 1;
    }

    n = read(sockfd, buf, 1024);
    if (n < 0)
    {
        perror("Error receiving data");
        return 1;
    }

    printf("The server replied: %s\n", buf);

    close(sockfd);
    return 0;
}