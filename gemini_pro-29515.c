//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"

int main() {
  int sockfd, n;
  struct sockaddr_in servaddr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(SERVER_PORT);
  inet_pton(AF_INET, SERVER_IP, &servaddr.sin_addr);

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    exit(EXIT_FAILURE);
  }

  // Send a message to the server
  char *message = "Turn on the lights";
  n = send(sockfd, message, strlen(message), 0);
  if (n < 0) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive a response from the server
  char buffer[1024];
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n < 0) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Print the response from the server
  printf("%s", buffer);

  // Close the socket
  close(sockfd);

  return 0;
}