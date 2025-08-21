//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/socket.h>

int main() {
  int sockfd, newsockfd, clientlen, n, i, portno = 8080;
  struct sockaddr_in serv_addr, client_addr;

  // Socket setup
  sockfd = socket(AF_INET, SOCK_STREAM, htons(portno));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind to port
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(portno);
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for clients
  while (1) {
    // Accept client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (newsockfd < 0) {
      perror("Error accepting client connection");
      continue;
    }

    // Client communication
    char buffer[1024];
    n = read(newsockfd, buffer, 1024);
    if (n > 0) {
      printf("Client: %s\n", buffer);
    }

    // Send response
    sprintf(buffer, "Server: Hello, %s!", client_addr.sin_addr.s_addr);
    write(newsockfd, buffer, strlen(buffer) + 1);

    // Close connection
    close(newsockfd);
  }

  return 0;
}