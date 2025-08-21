//GEMINI-pro DATASET v1.0 Category: Networking ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Create a socket.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Bind the socket to an address.
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(8080);
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for connections.
  if (listen(sockfd, 5) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Accept a connection.
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  int clientfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
  if (clientfd == -1) {
    perror("accept");
    return EXIT_FAILURE;
  }

  // Send a message to the client.
  char *message = "Hello, world!\n";
  if (send(clientfd, message, strlen(message), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive a message from the client.
  char buffer[1024];
  int nbytes = recv(clientfd, buffer, sizeof(buffer), 0);
  if (nbytes == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Print the message from the client.
  printf("Received: %s", buffer);

  // Close the socket.
  close(clientfd);
  close(sockfd);

  return EXIT_SUCCESS;
}