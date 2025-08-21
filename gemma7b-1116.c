//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_PORT 8080

void handle_client(int sockfd) {
  char buff[1024];
  memset(buff, 0, 1024);

  // Read client message
  int read_bytes = read(sockfd, buff, 1024);
  if (read_bytes > 0) {
    // Print client message
    printf("Client: %s\n", buff);

    // Send server response
    sprintf(buff, "Server: Hello, %s!", buff);
    write(sockfd, buff, strlen(buff) + 1);
  } else {
    printf("Error reading client message.\n");
  }

  close(sockfd);
}

int main() {
  int sockfd, client_sockfd;
  struct sockaddr_in server_addr, client_addr;
  unsigned int server_port = SERVER_PORT;

  // Create socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
  if (sockfd < 0) {
    perror("Error creating socket.");
    exit(1);
  }

  // Bind socket to port
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(server_port);
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket.");
    exit(1);
  }

  // Listen for clients
  while (1) {
    // Accept client connection
    client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (client_sockfd < 0) {
      perror("Error accepting client connection.");
      continue;
    }

    // Handle client
    handle_client(client_sockfd);
  }

  close(sockfd);
  return 0;
}