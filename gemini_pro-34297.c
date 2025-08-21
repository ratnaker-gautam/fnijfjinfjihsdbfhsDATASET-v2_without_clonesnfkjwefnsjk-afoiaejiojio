//GEMINI-pro DATASET v1.0 Category: Networking ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Bind the socket to an IP address and port
  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
  servaddr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(sockfd, 5) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Accept an incoming connection
  struct sockaddr_in cliaddr;
  socklen_t clilen = sizeof(cliaddr);
  int connfd = accept(sockfd, (struct sockaddr*)&cliaddr, &clilen);
  if (connfd == -1) {
    perror("accept");
    return EXIT_FAILURE;
  }

  // Send a welcome message to the client
  const char* welcome_msg = "Welcome to the server!\n";
  if (send(connfd, welcome_msg, strlen(welcome_msg), 0) == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Receive a message from the client
  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));
  int n = recv(connfd, buffer, sizeof(buffer) - 1, 0);
  if (n == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }

  // Print the message received from the client
  printf("Client: %s\n", buffer);

  // Close the connection
  close(connfd);
  close(sockfd);

  return EXIT_SUCCESS;
}