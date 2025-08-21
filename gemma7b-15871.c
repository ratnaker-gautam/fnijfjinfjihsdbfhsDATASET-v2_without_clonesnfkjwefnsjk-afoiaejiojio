//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netdb.h>
#include <time.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in server_addr, client_addr;
  char buffer[BUFFER_SIZE];
  int bytes_read, bytes_written;
  time_t start_time, end_time;
  double latency, throughput;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind the socket to a port
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SERVER_PORT);
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for clients
  while (1) {
    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
      perror("Error accepting client connection");
      continue;
    }

    // Start the timer
    start_time = time(NULL);

    // Read data from the client
    bytes_read = read(newsockfd, buffer, BUFFER_SIZE);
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

    // Calculate latency and throughput
    latency = (double)(end_time - start_time) / 2;
    throughput = (double)bytes_read / latency;

    // Print the results
    printf("Client IP: %s\n", client_addr.sin_addr.s_addr);
    printf("Latency: %.2f seconds\n", latency);
    printf("Throughput: %.2f Mbps\n", throughput);
    printf("\n");

    // Close the client connection
    close(newsockfd);
  }

  return 0;
}