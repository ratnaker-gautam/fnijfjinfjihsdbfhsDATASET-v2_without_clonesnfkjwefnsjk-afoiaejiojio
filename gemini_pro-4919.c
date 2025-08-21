//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, len;
  struct sockaddr_in servaddr, cliaddr;

  // Create a TCP socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Set the socket options
  int opt = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("setsockopt");
    return EXIT_FAILURE;
  }

  // Initialize the server address
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = INADDR_ANY;
  servaddr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Accept an incoming connection
  len = sizeof(cliaddr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
  if (newsockfd == -1) {
    perror("accept");
    return EXIT_FAILURE;
  }

  // Read the message from the client
  char buffer[256];
  int n = read(newsockfd, buffer, sizeof(buffer));
  if (n == -1) {
    perror("read");
    return EXIT_FAILURE;
  }

  // Process the message
  printf("Message from client: %s\n", buffer);

  // Write a response to the client
  char *response = "Hello from the server!";
  n = write(newsockfd, response, strlen(response));
  if (n == -1) {
    perror("write");
    return EXIT_FAILURE;
  }

  // Close the connection
  close(newsockfd);
  close(sockfd);

  return EXIT_SUCCESS;
}