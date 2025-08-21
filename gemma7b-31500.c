//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>

#define MAX_CLIENTS 10

int main() {
  int sockfd, newsockfd, client_fd[MAX_CLIENTS], i = 0;
  char buffer[1024];
  struct sockaddr_in server_addr, client_addr;

  // Socket setup
  sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind to port
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for clients
  listen(sockfd, MAX_CLIENTS);

  // Client connection loop
  while (i < MAX_CLIENTS) {
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
      perror("Error accepting client");
      continue;
    }

    // Client communication
    client_fd[i] = newsockfd;
    i++;

    // Send and receive data
    printf("Client connected: %d\n", client_fd[i - 1]);
    while (1) {
      memset(buffer, 0, 1024);
      int bytes_read = read(client_fd[i - 1], buffer, 1024);
      if (bytes_read > 0) {
        printf("Received: %s\n", buffer);
        write(client_fd[i - 1], buffer, bytes_read);
      } else if (bytes_read == 0) {
        printf("Client disconnected: %d\n", client_fd[i - 1]);
        close(client_fd[i - 1]);
        break;
      } else {
        perror("Error reading/writing");
      }
    }
  }

  // Close the socket
  close(sockfd);

  return 0;
}