//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>

#define MAX_HOSTS 1024

int main()
{
    int i, host_count = 0, sockfd, ping_status;
    char hostname[MAX_HOSTS][256];
    struct sockaddr_in servaddr;

    // Allocate memory for hostnames
    malloc(MAX_HOSTS * sizeof(hostname));

    // Get hostnames from the user
    printf("Enter the list of hostnames, separated by commas: ");
    fgets(hostname, MAX_HOSTS * 256, stdin);

    // Split the hostname list into individual hosts
    char *host_list = strtok(hostname, ",");
    while (host_list)
    {
        strcpy(hostname[host_count], host_list);
        host_count++;
        host_list = strtok(NULL, ",");
    }

    // Create a socket for pinging
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8));
    servaddr.sin_port = htons(5000);

    // Ping each host
    for (i = 0; i < host_count; i++)
    {
        servaddr.sin_addr.s_addr = inet_aton(hostname[i]);
        ping_status = sendto(sockfd, "Ping", 5, 0, (struct sockaddr *)&servaddr, sizeof(servaddr));
        if (ping_status == -1)
        {
            perror("Error sending ping");
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}