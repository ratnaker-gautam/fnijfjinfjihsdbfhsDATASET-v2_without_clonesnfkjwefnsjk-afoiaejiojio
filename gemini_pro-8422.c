//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
  // Let's start by creating a socket, shall we?
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(EXIT_FAILURE);
  }

  // Now, let's set sail for the vast expanse of IP addresses!
  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(80); // The trusty port for HTTP
  if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
    perror("Error converting IP address");
    exit(EXIT_FAILURE);
  }

  // Time to connect to our destination!
  if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error connecting");
    exit(EXIT_FAILURE);
  }

  // Now, let's craft our HTTP request like master wordsmiths!
  const char *request = "GET /index.html HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n";
  int sent = send(sockfd, request, strlen(request), 0);
  if (sent < 0) {
    perror("Error sending request");
    exit(EXIT_FAILURE);
  }

  // Prepare to receive the server's response with bated breath!
  char buffer[1024];
  int received;
  while ((received = recv(sockfd, buffer, sizeof(buffer), 0)) > 0) {
    // Let's unravel the mysteries of the server's reply!
    printf("%s", buffer);
  }
  if (received < 0) {
    perror("Error receiving response");
    exit(EXIT_FAILURE);
  }

  // Our quest has come to an end, brave coder!
  close(sockfd);
  return 0;
}