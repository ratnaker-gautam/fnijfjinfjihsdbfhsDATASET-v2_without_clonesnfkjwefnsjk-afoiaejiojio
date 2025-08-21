//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[])
{
    int sockfd, n;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("socket failed");
        return 1;
    }

    // Prepare server address struct
    bzero((char *) &servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(8080);

    // Bind socket to local address
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0)
    {
        perror("bind failed");
        return 1;
    }

    // Listen for incoming connections
    listen(sockfd, 5);
    clilen = sizeof(cliaddr);

    while (1)
    {
        if ((n = accept(sockfd, (struct sockaddr *) &cliaddr, &clilen)) < 0)
        {
            perror("accept failed");
            return 1;
        }

        printf("Connection accepted from %s\n", inet_ntoa(cliaddr.sin_addr));

        // Read data from client
        char buf[256];
        bzero(buf, sizeof(buf));
        n = read(sockfd, buf, sizeof(buf) - 1);
        buf[n] = '\0';
        printf("Client said: %s\n", buf);

        // Send data to client
        write(sockfd, "Hello from server!\n", 16);

        // Close connection
        close(sockfd);
    }

    return 0;
}