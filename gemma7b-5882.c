//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>

#define SERVER_PORT 8080

int main() {
  int sockfd, port, clientlen, recvlen;
  char buf[1024];
  struct sockaddr_in server_addr, client_addr;

  // Socket setup
  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Bind the socket
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SERVER_PORT);
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for clients
  while (1) {
    clientlen = sizeof(client_addr);
    // Accept a client connection
    sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
    if (sockfd < 0) {
      perror("Error accepting client connection");
      continue;
    }

    // Receive data from the client
    recvlen = recv(sockfd, buf, 1024, 0);
    if (recvlen < 0) {
      perror("Error receiving data");
      close(sockfd);
      continue;
    }

    // Send data back to the client
    send(sockfd, buf, recvlen, 0);

    // Close the connection
    close(sockfd);
  }

  return 0;
}