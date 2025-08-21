//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

void handle_client(int sockfd) {
  char buffer[1024];
  memset(buffer, 0, 1024);

  // Read client message
  int read_bytes = read(sockfd, buffer, 1024);
  if (read_bytes > 0) {
    // Print client message
    printf("Client: %s\n", buffer);

    // Send server message
    sprintf(buffer, "Server: Hello, %s!", buffer);
    write(sockfd, buffer, strlen(buffer) + 1);
  }

  close(sockfd);
}

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in server_addr, client_addr;

  // Create socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind socket to port
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for clients
  while (1) {
    // Accept client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
      perror("Error accepting client connection");
      continue;
    }

    // Handle client
    handle_client(newsockfd);
  }

  close(sockfd);
  return 0;
}