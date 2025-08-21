//GEMINI-pro DATASET v1.0 Category: Network Packet Monitoring ; Style: visionary
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PKT_SIZE 65536

int main()
{
    int sockfd, n, counter = 0;
    char buffer[MAX_PKT_SIZE];
    struct sockaddr_in serv_addr;

    /* Create a raw socket for sniffing */
    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sockfd < 0)
    {
        perror("socket");
        exit(1);
    }

    /* Bind the socket to the network interface */
    memset((char *)&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(80);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("bind");
        exit(1);
    }

    /* Start sniffing packets */
    printf("Packet Sniffer Running...\n");
    while (1)
    {
        memset(buffer, 0, MAX_PKT_SIZE);
        n = recvfrom(sockfd, buffer, MAX_PKT_SIZE, 0, NULL, NULL);
        if (n < 0)
        {
            perror("recvfrom");
            continue;
        }

        // Insert your packet parsing and analysis code here

        counter++;
        if (counter % 100 == 0)
        {
            printf("Received %d packets\n", counter);
        }
    }

    /* Close the socket */
    close(sockfd);

    return 0;
}