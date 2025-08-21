//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  int sockfd;
  struct sockaddr_in servaddr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Set the server address
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
  servaddr.sin_port = htons(80);

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("connect");
    exit(1);
  }

  // Send a request to the server
  const char *request = "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n";
  if (send(sockfd, request, strlen(request), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive a response from the server
  char buffer[1024];
  int nbytes = recv(sockfd, buffer, sizeof(buffer), 0);
  if (nbytes == -1) {
    perror("recv");
    exit(1);
  }

  // Print the response from the server
  printf("%s", buffer);

  // Close the socket
  close(sockfd);

  return 0;
}