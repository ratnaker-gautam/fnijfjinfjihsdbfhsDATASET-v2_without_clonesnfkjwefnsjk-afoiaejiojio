//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define SERVER_PORT 5000

#define MAX_BUFFER_SIZE 1024

int main() {
  int sockfd, newsockfd, client_addr_len;
  struct sockaddr_in client_addr;
  char buffer[MAX_BUFFER_SIZE];
  int bytes_read, bytes_written, total_bytes_read = 0, total_bytes_written = 0, start_time, end_time;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Listen for clients
  while (1) {
    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (newsockfd < 0) {
      perror("Error accepting client connection");
      continue;
    }

    // Start the timer
    start_time = time(NULL);

    // Read data from the client
    bytes_read = read(newsockfd, buffer, MAX_BUFFER_SIZE);
    if (bytes_read < 0) {
      perror("Error reading data");
      close(newsockfd);
      continue;
    }

    // Write data to the client
    bytes_written = write(newsockfd, buffer, bytes_read);
    if (bytes_written < 0) {
      perror("Error writing data");
      close(newsockfd);
      continue;
    }

    // End the timer
    end_time = time(NULL);

    // Calculate the time taken
    int time_taken = end_time - start_time;

    // Calculate the total number of bytes read and written
    total_bytes_read += bytes_read;
    total_bytes_written += bytes_written;

    // Print the results
    printf("Client connection: \n");
    printf("   Total bytes read: %d\n", total_bytes_read);
    printf("   Total bytes written: %d\n", total_bytes_written);
    printf("   Time taken: %d seconds\n", time_taken);
    printf("------------------------\n");

    // Close the client connection
    close(newsockfd);
  }

  return 0;
}