//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Create a socket.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set up the socket address.
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(80);
  if (inet_pton(AF_INET, "example.com", &server_addr.sin_addr) != 1) {
    perror("inet_pton");
    exit(EXIT_FAILURE);
  }

  // Connect to the server.
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    exit(EXIT_FAILURE);
  }

  // Send the HTTP request.
  const char *request = "GET / HTTP/1.1\r\nHost: example.com\r\n\r\n";
  if (send(sockfd, request, strlen(request), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the HTTP response.
  char buffer[1024];
  int n;
  while ((n = recv(sockfd, buffer, sizeof(buffer), 0)) > 0) {
    if (write(1, buffer, n) == -1) {
      perror("write");
      exit(EXIT_FAILURE);
    }
  }

  // Close the socket.
  close(sockfd);

  return EXIT_SUCCESS;
}