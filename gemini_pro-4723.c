//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>

int main()
{
        int sockfd, n;
        struct sockaddr_in servaddr;
        char buffer[1024];

        // Creating a UDP socket
        sockfd = socket(AF_INET, SOCK_DGRAM, 0);
        if (sockfd == -1)
        {
                perror("socket creation failed");
                exit(EXIT_FAILURE);
        }

        // Setting up the server address
        memset(&servaddr, 0, sizeof(servaddr));
        servaddr.sin_family = AF_INET;
        servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
        servaddr.sin_port = htons(8080);

        // Sending data to the server
        char *data = "Hello, world!";
        n = sendto(sockfd, data, strlen(data), 0, (const struct sockaddr *)&servaddr, sizeof(servaddr));
        if (n == -1)
        {
                perror("sendto failed");
                exit(EXIT_FAILURE);
        }

        // Receiving data from the server
        n = recvfrom(sockfd, buffer, sizeof(buffer), 0, NULL, NULL);
        if (n == -1)
        {
                perror("recvfrom failed");
                exit(EXIT_FAILURE);
        }

        // Printing the data received from the server
        printf("Received data: %s\n", buffer);

        // Closing the socket
        close(sockfd);

        return 0;
}