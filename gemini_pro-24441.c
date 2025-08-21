//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, valread;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[1024];
  int addrlen = sizeof(cli_addr);

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set the server address
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Listen for connections
  if (listen(sockfd, 5) < 0) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  // Accept a connection
  newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);
  if (newsockfd < 0) {
    perror("accept");
    exit(EXIT_FAILURE);
  }

  // Read the message from the client
  valread = read(newsockfd, buffer, 1024);
  if (valread < 0) {
    perror("read");
    exit(EXIT_FAILURE);
  }

  // Print the message from the client
  printf("Message from client: %s\n", buffer);

  // Write a message to the client
  char *message = "Hello from the server!";
  if (write(newsockfd, message, strlen(message)) < 0) {
    perror("write");
    exit(EXIT_FAILURE);
  }

  // Close the connection
  close(newsockfd);
  close(sockfd);

  return 0;
}