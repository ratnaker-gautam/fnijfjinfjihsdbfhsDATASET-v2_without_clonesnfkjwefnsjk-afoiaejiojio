//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Specify the server address and port
  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(80);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    return EXIT_FAILURE;
  }

  // Send an HTTP request
  char request[] = "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n";
  if (send(sockfd, request, strlen(request), 0) < 0) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive the HTTP response
  char response[4096];
  int n = recv(sockfd, response, sizeof(response), 0);
  if (n < 0) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Print the HTTP response
  printf("%s", response);

  // Close the socket
  close(sockfd);

  return EXIT_SUCCESS;
}