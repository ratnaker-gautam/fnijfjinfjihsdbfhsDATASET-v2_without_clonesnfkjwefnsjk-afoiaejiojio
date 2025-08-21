//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: expert-level
#include <stdio.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define SERVER_PORT 5000
#define BUFFER_SIZE 1024

int main() {
  int sockfd, newsockfd, port, clientlen;
  struct sockaddr_in server_addr, client_addr;
  char buffer[BUFFER_SIZE];
  time_t start_time, end_time, total_time;
  int packets_sent = 0, packets_received = 0;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    return 1;
  }

  // Bind the socket to a port
  server_addr.sin_port = htons(SERVER_PORT);
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    return 1;
  }

  // Listen for clients
  clientlen = sizeof(client_addr);
  newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
  if (newsockfd < 0) {
    perror("Error accepting client");
    return 1;
  }

  // Start the timer
  start_time = time(NULL);

  // Send and receive packets
  while (1) {
    // Send a packet
    printf("Enter message: ");
    fgets(buffer, BUFFER_SIZE, stdin);
    send(newsockfd, buffer, BUFFER_SIZE, 0);
    packets_sent++;

    // Receive a packet
    recv(newsockfd, buffer, BUFFER_SIZE, 0);
    packets_received++;
  }

  // Stop the timer
  end_time = time(NULL);
  total_time = end_time - start_time;

  // Calculate the average packet delay
  int average_delay = (packets_received - packets_sent) * total_time / packets_sent;

  // Print the results
  printf("Total packets sent: %d\n", packets_sent);
  printf("Total packets received: %d\n", packets_received);
  printf("Total time: %d seconds\n", total_time);
  printf("Average packet delay: %d milliseconds\n", average_delay);

  // Close the socket
  close(sockfd);
  close(newsockfd);

  return 0;
}