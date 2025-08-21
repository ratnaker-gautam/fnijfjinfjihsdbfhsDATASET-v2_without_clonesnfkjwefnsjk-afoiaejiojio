//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>
#include <sys/stat.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    int sockfd, newsockfd, portno = 50001, clientlen, i, j, k, flag = 0;
    char buffer[MAX_BUFFER_SIZE], filename[256], hostname[256], timestamp[256];
    struct sockaddr_in serv_addr, client_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));

    // Bind the socket to a port
    serv_addr.sin_port = htons(portno);
    serv_addr.sin_family = AF_INET;
    bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    // Listen for clients
    clientlen = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);

    // Get the client's hostname and filename
    gethostname(client_addr.sin_addr.s_addr, hostname);
    recv(newsockfd, filename, 256, 0);

    // Get the client's timestamp
    time_t t = time(NULL);
    strftime(timestamp, 256, "%Y-%m-%d %H:%M:%S", localtime(&t));

    // Monitor the client's QoS
    while (flag == 0)
    {
        // Receive the client's data
        recv(newsockfd, buffer, MAX_BUFFER_SIZE, 0);

        // Calculate the data's length
        k = strlen(buffer);

        // Print the data's length
        printf("%s - %s - %d bytes\n", hostname, timestamp, k);

        // Check if the client has sent a quit message
        if (strcmp(buffer, "quit") == 0)
        {
            flag = 1;
        }
    }

    // Close the socket
    close(newsockfd);

    return 0;
}