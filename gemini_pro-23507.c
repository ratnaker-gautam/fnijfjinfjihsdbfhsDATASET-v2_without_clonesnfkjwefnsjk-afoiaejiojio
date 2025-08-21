//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: realistic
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

  // Bind the socket to an address and port
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(8080);
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Accept incoming connections
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  int client_sockfd;
  while ((client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len)) != -1) {
    // Handle the client connection
    char buffer[1024];
    if (recv(client_sockfd, buffer, sizeof(buffer), 0) == -1) {
      perror("recv");
      return EXIT_FAILURE;
    }

    // Parse the HTTP request
    char *path = strtok(buffer, " ");
    char *version = strtok(NULL, "\r\n");

    // Create a response
    char response[1024];
    snprintf(response, sizeof(response), "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nContent-Length: %d\r\n\r\nHello, world!", strlen("Hello, world!"));

    // Send the response
    if (send(client_sockfd, response, strlen(response), 0) == -1) {
      perror("send");
      return EXIT_FAILURE;
    }

    // Close the client connection
    if (close(client_sockfd) == -1) {
      perror("close");
      return EXIT_FAILURE;
    }
  }

  // Close the socket
  if (close(sockfd) == -1) {
    perror("close");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}