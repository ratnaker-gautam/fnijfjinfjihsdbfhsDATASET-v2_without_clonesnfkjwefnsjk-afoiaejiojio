//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_SIZE 1024

int main() {
  int sockfd, newsockfd, valread;
  struct sockaddr_in servaddr, cliaddr;
  char buffer[MAX_SIZE];
  int len;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Set socket options
  setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &valread, sizeof(valread));

  // Initialize server address
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = INADDR_ANY;
  servaddr.sin_port = htons(PORT);

  // Bind socket to address
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("bind");
    exit(1);
  }

  // Listen for connections
  if (listen(sockfd, 3) < 0) {
    perror("listen");
    exit(1);
  }

  // Accept a connection
  len = sizeof(cliaddr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
  if (newsockfd < 0) {
    perror("accept");
    exit(1);
  }

  // Read data from client
  while ((valread = read(newsockfd, buffer, MAX_SIZE)) > 0) {
    // Process data
    printf("Received data: %s\n", buffer);

    // Send data back to client
    write(newsockfd, buffer, valread);
  }

  // Close connection
  close(newsockfd);
  close(sockfd);

  return 0;
}