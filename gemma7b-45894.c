//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: invasive
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <stdlib.h>

#define QoS_PORT 50001

int main()
{
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, client_addr;
    char buffer[1024];
    int bytes_read, total_bytes_read = 0, i = 0;
    float rtt_ms, average_rtt_ms = 0.0f;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons( QoS_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons( QoS_PORT);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
        perror("Error accepting client connection");
        exit(1);
    }

    // Read data from the client
    while ((bytes_read = read(newsockfd, buffer, 1024)) > 0)
    {
        total_bytes_read += bytes_read;
        average_rtt_ms = (average_rtt_ms * i + rtt_ms) / (i + 1);
        i++;

        // Print the data
        printf("Received %d bytes from %s: %s", bytes_read, client_addr.sin_addr.s_addr, buffer);

        // Send a response to the client
        write(newsockfd, buffer, bytes_read);
    }

    // Close the socket
    close(newsockfd);
    close(sockfd);

    // Print the total number of bytes read and the average round-trip time
    printf("Total bytes read: %d\n", total_bytes_read);
    printf("Average round-trip time: %.2f ms\n", average_rtt_ms);

    return 0;
}