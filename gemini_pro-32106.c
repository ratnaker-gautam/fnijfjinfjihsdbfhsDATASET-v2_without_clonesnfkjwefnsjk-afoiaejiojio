//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110

int main() {
  // Initialize variables
  int sockfd;
  char buffer[1024];
  struct sockaddr_in server_addr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Set the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(POP3_PORT);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    exit(1);
  }

  // Receive the welcome message from the server
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Print the welcome message
  printf("%s", buffer);

  // Send the USER command to the server
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "USER username\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive the response from the server
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Print the response from the server
  printf("%s", buffer);

  // Send the PASS command to the server
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "PASS password\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive the response from the server
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Print the response from the server
  printf("%s", buffer);

  // Send the LIST command to the server
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "LIST\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Receive the response from the server
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Print the response from the server
  printf("%s", buffer);

  // Send the QUIT command to the server
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "QUIT\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Close the socket
  close(sockfd);

  return 0;
}