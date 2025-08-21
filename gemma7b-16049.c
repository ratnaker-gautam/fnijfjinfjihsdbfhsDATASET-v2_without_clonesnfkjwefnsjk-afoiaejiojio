//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: Linus Torvalds
#include <stdio.h>
#include <netdb.h>
#include <unistd.h>

int main() {
  int sockfd, newsockfd, port, n, clientlen;
  struct sockaddr_in server_addr, client_addr;

  // Listen on port 8080
  port = 8080;
  sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
  if (sockfd < 0) {
    perror("Error listening on port");
    return 1;
  }

  // Create a buffer to store client data
  char buffer[1024];

  // Accept client connections
  clientlen = sizeof(client_addr);
  newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    return 1;
  }

  // Send a welcome message to the client
  n = write(newsockfd, "Hello, world!", 13);
  if (n < 0) {
    perror("Error sending message");
    return 1;
  }

  // Receive client data
  n = read(newsockfd, buffer, 1024);
  if (n < 0) {
    perror("Error reading data");
    return 1;
  }

  // Print client data
  printf("Client said: %s\n", buffer);

  // Close the connection
  close(newsockfd);
  close(sockfd);

  return 0;
}