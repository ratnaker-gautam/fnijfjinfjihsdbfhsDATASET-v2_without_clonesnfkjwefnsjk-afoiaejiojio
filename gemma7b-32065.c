//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <sys/time.h>

#define MAX_BUFFER_SIZE 1024
#define TIMEOUT_SECONDS 5

int main() {
  int sockfd, newsockfd, portno, n, i, recv_size, send_size, bytes_sent, bytes_received;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[MAX_BUFFER_SIZE];
  time_t start_time, end_time, elapsed_time;

  // Bind a socket to a specific port
  sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
  if (sockfd < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  listen(sockfd, 5);

  // Accept a connection
  newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, NULL);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  // Start the timer
  start_time = time(NULL);

  // Exchange data
  while (1) {
    // Receive data
    recv_size = recv(newsockfd, buffer, MAX_BUFFER_SIZE, 0);
    if (recv_size < 0) {
      perror("Error receiving data");
      break;
    }

    // Send data
    send_size = send(newsockfd, buffer, recv_size, 0);
    if (send_size < 0) {
      perror("Error sending data");
      break;
    }

    // Check if the client has sent an end-of-message signal
    if (buffer[0] == '\0') {
      break;
    }
  }

  // End the timer
  end_time = time(NULL);

  // Calculate elapsed time
  elapsed_time = end_time - start_time;

  // Print the results
  printf("Client IP: %s\n", cli_addr.sin_addr.s_addr);
  printf("Elapsed time: %ld seconds\n", elapsed_time);
  printf("Total bytes received: %d\n", bytes_received);
  printf("Total bytes sent: %d\n", bytes_sent);

  // Close the connection
  close(newsockfd);

  return 0;
}