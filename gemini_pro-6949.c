//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
  int sockfd, port = 80;
  struct sockaddr_in server_addr;
  char *host = "example.com";
  char buffer[1024];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(port);
  server_addr.sin_addr.s_addr = inet_addr(host);

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    exit(1);
  }

  // Send a request to the server
  sprintf(buffer, "GET / HTTP/1.1\r\nHost: %s\r\n\r\n", host);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive a response from the server
  int bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
  if (bytes_received == -1) {
    perror("recv");
    exit(1);
  }

  // Print the response
  printf("%s", buffer);

  // Close the socket
  close(sockfd);

  return 0;
}