//Gemma-7B DATASET v1.0 Category: Building a POP3 Client ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT 143

int main() {
  int sockfd, newsockfd, n;
  char buffer[1024];
  struct sockaddr_in serv_addr;
  struct sockaddr_in client_addr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind the socket to a port
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for clients
  newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
  if (newsockfd < 0) {
    perror("Error accepting client");
    exit(1);
  }

  // Receive mail from client
  n = recv(newsockfd, buffer, 1024, 0);
  if (n < 0) {
    perror("Error receiving mail");
    exit(1);
  }

  // Print mail to the console
  printf("Received mail from %s:%d\n", client_addr.sin_addr.s_addr, client_addr.sin_port);
  printf("Mail: %s\n", buffer);

  // Close the socket
  close(newsockfd);
  close(sockfd);

  return 0;
}