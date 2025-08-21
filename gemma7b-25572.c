//Gemma-7B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/time.h>

#define SERVER_PORT 8080
#define MAX_PACKET_SIZE 1024

typedef struct {
  int seq_num;
  char data[MAX_PACKET_SIZE];
} Packet;

int main() {
  int sockfd, clientfd;
  struct sockaddr_in server_addr, client_addr;
  Packet packet;
  time_t start_time, end_time;
  double delay;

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
  clientfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
  if (clientfd < 0) {
    perror("Error accepting client");
    exit(1);
  }

  // Receive a packet
  recv(clientfd, &packet, sizeof(packet), 0);

  // Start the timer
  start_time = time(NULL);

  // Send the packet back
  send(clientfd, &packet, sizeof(packet), 0);

  // End the timer
  end_time = time(NULL);

  // Calculate the delay
  delay = (double)(end_time - start_time) * 1000;

  // Print the delay
  printf("The delay is: %.2f ms\n", delay);

  // Close the socket
  close(sockfd);
  close(clientfd);

  return 0;
}