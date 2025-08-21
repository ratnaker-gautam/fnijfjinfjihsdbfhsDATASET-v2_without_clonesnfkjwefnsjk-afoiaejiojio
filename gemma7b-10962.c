//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define SERVER_PORT 8888
#define MAX_BUFFER_SIZE 1024

int main() {
  int sockfd, client_sockfd, new_sockfd;
  struct sockaddr_in server_addr, client_addr;
  char buffer[MAX_BUFFER_SIZE];
  int bytes_read, bytes_written, total_bytes_read = 0, total_bytes_written = 0;
  time_t start_time, end_time, elapsed_time;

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
    new_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (new_sockfd < 0) {
      perror("Error accepting client connection");
      continue;
    }

    // Start the timer
    start_time = time(NULL);

    // Read data from the client
    bytes_read = read(new_sockfd, buffer, MAX_BUFFER_SIZE);
    if (bytes_read < 0) {
      perror("Error reading data");
      close(new_sockfd);
      continue;
    }

    // Write data to the client
    bytes_written = write(new_sockfd, buffer, bytes_read);
    if (bytes_written < 0) {
      perror("Error writing data");
      close(new_sockfd);
      continue;
    }

    // End the timer
    end_time = time(NULL);

    // Calculate the elapsed time
    elapsed_time = end_time - start_time;

    // Print the results
    printf("Client IP: %s\n", client_addr.sin_addr.s_addr);
    printf("Bytes read: %d\n", bytes_read);
    printf("Bytes written: %d\n", bytes_written);
    printf("Elapsed time: %ld seconds\n", elapsed_time);
    printf("------------------------\n");

    // Close the client connection
    close(new_sockfd);
  }

  return 0;
}