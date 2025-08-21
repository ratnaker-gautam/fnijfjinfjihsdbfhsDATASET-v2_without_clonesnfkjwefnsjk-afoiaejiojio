//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Bind the socket to an address
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(12345);
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    close(sockfd);
    return EXIT_FAILURE;
  }

  // Listen for connections
  if (listen(sockfd, 5) == -1) {
    perror("listen");
    close(sockfd);
    return EXIT_FAILURE;
  }

  // Accept a connection
  int newsockfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
  if (newsockfd == -1) {
    perror("accept");
    close(sockfd);
    return EXIT_FAILURE;
  }

  // Read data from the client
  char buffer[1024];
  int n = read(newsockfd, buffer, sizeof(buffer));
  if (n == -1) {
    perror("read");
    close(sockfd);
    close(newsockfd);
    return EXIT_FAILURE;
  }

  // Print the data
  printf("Received: %s\n", buffer);

  // Write data to the client
  char *msg = "Hello, world!\n";
  n = write(newsockfd, msg, strlen(msg));
  if (n == -1) {
    perror("write");
    close(sockfd);
    close(newsockfd);
    return EXIT_FAILURE;
  }

  // Close the connections
  close(newsockfd);
  close(sockfd);

  return EXIT_SUCCESS;
}