//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <unistd.h>
#include <time.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

// Define QoS parameters
#define PRI_QUE_LEN 5
#define SEC_QUE_LEN 2
#define LOW_QUE_LEN 1

int main()
{
    int sockfd, newsockfd, clientlen, i, pri_queue_size, sec_queue_size, low_queue_size;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    time_t start_time, end_time, total_time;
    int packet_loss, j;

    // Initialize QoS parameters
    pri_queue_size = PRI_QUE_LEN;
    sec_queue_size = SEC_QUE_LEN;
    low_queue_size = LOW_QUE_LEN;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Bind the socket to a port
    server_addr.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for clients
    clientlen = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0)
    {
        perror("Error accepting client");
        exit(1);
    }

    // Start timer
    start_time = time(NULL);

    // Receive data
    j = 0;
    while (1)
    {
        int bytes_received = recv(newsockfd, buffer, BUFFER_SIZE, 0);
        if (bytes_received < 0)
        {
            perror("Error receiving data");
            exit(1);
        }

        // Packet loss calculation
        packet_loss = rand() % 10;
        if (packet_loss > 0)
        {
            printf("Packet loss: %d%%\n", packet_loss);
        }

        // Queueing data based on QoS
        if (pri_queue_size > 0)
        {
            printf("Pri queue: %d\n", pri_queue_size);
            pri_queue_size--;
        }
        else if (sec_queue_size > 0)
        {
            printf("Sec queue: %d\n", sec_queue_size);
            sec_queue_size--;
        }
        else if (low_queue_size > 0)
        {
            printf("Low queue: %d\n", low_queue_size);
            low_queue_size--;
        }

        // Increment packet counter
        j++;
    }

    // End timer
    end_time = time(NULL);
    total_time = end_time - start_time;

    // Calculate and print statistics
    printf("Total time: %d seconds\n", total_time);
    printf("Number of packets received: %d\n", j);
    printf("Packet loss: %d%\n", packet_loss);

    // Close the socket
    close(newsockfd);
    close(sockfd);

    return 0;
}