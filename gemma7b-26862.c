//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <string.h>

#define MAX_PINGS 10

int main() {
  int sockfd, port = 5000, i, j, numPings = 0, status;
  char buf[1024];
  struct sockaddr_in servAddr;
  struct hostent *host;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_DGRAM, htons(port));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Set up the server address
  servAddr.sin_family = AF_INET;
  servAddr.sin_port = htons(port);
  servAddr.sin_addr.s_addr = inet_addr("192.168.1.1");

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servAddr, sizeof(servAddr)) < 0) {
    perror("Error connecting to server");
    exit(1);
  }

  // Send and receive pings
  for (i = 0; i < MAX_PINGS; i++) {
    printf("Sending ping...\n");
    sprintf(buf, "Ping!");
    send(sockfd, buf, sizeof(buf), 0);

    printf("Waiting for ping reply...\n");
    recv(sockfd, buf, sizeof(buf), 0);

    printf("Received ping reply: %s\n", buf);
    numPings++;
  }

  // Close the socket
  close(sockfd);

  // Print the number of pings
  printf("Number of pings: %d\n", numPings);

  return 0;
}