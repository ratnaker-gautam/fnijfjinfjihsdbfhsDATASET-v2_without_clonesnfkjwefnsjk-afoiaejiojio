//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  int sockfd, portno;
  struct sockaddr_in serv_addr;
  char buffer[256];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return 1;
  }

  // Set the server address
  portno = 80;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
  serv_addr.sin_port = htons(portno);

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("connect");
    return 1;
  }

  // Send a request to the server
  const char *request = "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n";
  if (send(sockfd, request, strlen(request), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive a response from the server
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer) - 1, 0) < 0) {
    perror("recv");
    return 1;
  }

  // Print the response
  printf("%s", buffer);

  // Close the socket
  close(sockfd);

  return 0;
}