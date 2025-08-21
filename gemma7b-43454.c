//Gemma-7B DATASET v1.0 Category: Internet Speed Test Application ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>

#define SERVER_PORT 8888

int main() {

    int sockfd, newsockfd, portno = SERVER_PORT, buffer_size = 1024, n, i, time_start, time_end, total_bytes = 0;
    char buffer[buffer_size];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Accept a connection
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Start the timer
    time_start = time(NULL);

    // Send and receive data
    while ((n = read(newsockfd, buffer, buffer_size)) > 0) {
        total_bytes += n;
    }

    // End the timer
    time_end = time(NULL);

    // Calculate the time taken
    int time_taken = time_end - time_start;

    // Print the results
    printf("Results:\n");
    printf("Total bytes received: %d\n", total_bytes);
    printf("Time taken: %d seconds\n", time_taken);
    printf("Speed: %.2f Mbps\n", (double)total_bytes / time_taken * 8);

    // Close the socket
    close(newsockfd);
    close(sockfd);

    return 0;
}