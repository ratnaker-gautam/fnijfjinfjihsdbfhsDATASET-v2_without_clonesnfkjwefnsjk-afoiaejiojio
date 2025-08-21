//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 5555
#define BUFFSIZE 1024

int main() {
  int sockfd, newsockfd, portno, n;
  struct sockaddr_in serv_addr, cli_addr;
  socklen_t clilen;
  char buffer[BUFFSIZE];

  // Initialize socket
  sockfd = socket(AF_INET, SOCK_DGRAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  // Set server address
  bzero((char *)&serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  // Bind socket to address
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  while (1) {
    printf("Waiting for client...\n");

    // Initialize client address
    bzero((char *)&cli_addr, sizeof(cli_addr));
    clilen = sizeof(cli_addr);

    // Receive data from client
    n = recvfrom(sockfd, buffer, BUFFSIZE, 0, (struct sockaddr *)&cli_addr, &clilen);
    if (n < 0) {
      perror("ERROR on recvfrom");
      continue;
    }

    // Process data
    printf("Received data: %s\n", buffer);

    // Send data back to client
    n = sendto(sockfd, buffer, n, 0, (struct sockaddr *)&cli_addr, clilen);
    if (n < 0) {
      perror("ERROR on sendto");
      continue;
    }
  }

  // Close socket
  close(sockfd);

  return 0;
}