//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

void handle_client(int sockfd) {
  char buf[1024];
  memset(buf, 0, 1024);

  // Receive data from client
  int bytes_received = recv(sockfd, buf, 1024, 0);

  // Check if client has sent data
  if (bytes_received > 0) {
    // Print client's message
    printf("Client: %s\n", buf);

    // Send data back to client
    send(sockfd, buf, bytes_received, 0);
  } else {
    printf("Client disconnected.\n");
  }
}

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in serv_addr, client_addr;
  socklen_t client_len;

  // Create socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));

  // Bind socket to port
  serv_addr.sin_port = htons(PORT);
  bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

  // Listen for client connections
  while (1) {
    // Accept client connection
    client_len = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);

    // Handle client connection
    handle_client(newsockfd);

    // Close client socket
    close(newsockfd);
  }

  return 0;
}