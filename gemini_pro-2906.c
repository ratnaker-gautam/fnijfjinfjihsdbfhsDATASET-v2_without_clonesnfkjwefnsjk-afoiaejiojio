//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110

int main() {
  // Open a TCP socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return 1;
  }

  // Connect to the POP3 server
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(POP3_PORT);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    return 1;
  }

  // Receive the welcome banner
  char buffer[1024];
  int bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
  if (bytes_received == -1) {
    perror("recv");
    return 1;
  }
  printf("Received welcome banner: %s", buffer);

  // Send the USER command
  const char *user = "username";
  sprintf(buffer, "USER %s\r\n", user);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return 1;
  }

  // Receive the response to the USER command
  bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
  if (bytes_received == -1) {
    perror("recv");
    return 1;
  }
  printf("Received response to USER command: %s", buffer);

  // Send the PASS command
  const char *pass = "password";
  sprintf(buffer, "PASS %s\r\n", pass);
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    return 1;
  }

  // Receive the response to the PASS command
  bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
  if (bytes_received == -1) {
    perror("recv");
    return 1;
  }
  printf("Received response to PASS command: %s", buffer);

  // Send the STAT command
  if (send(sockfd, "STAT\r\n", 6, 0) == -1) {
    perror("send");
    return 1;
  }

  // Receive the response to the STAT command
  bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
  if (bytes_received == -1) {
    perror("recv");
    return 1;
  }
  printf("Received response to STAT command: %s", buffer);

  // Send the LIST command
  if (send(sockfd, "LIST\r\n", 6, 0) == -1) {
    perror("send");
    return 1;
  }

  // Receive the response to the LIST command
  bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
  if (bytes_received == -1) {
    perror("recv");
    return 1;
  }
  printf("Received response to LIST command: %s", buffer);

  // Send the RETR command
  if (send(sockfd, "RETR 1\r\n", 8, 0) == -1) {
    perror("send");
    return 1;
  }

  // Receive the response to the RETR command
  bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
  if (bytes_received == -1) {
    perror("recv");
    return 1;
  }
  printf("Received response to RETR command: %s", buffer);

  // Send the QUIT command
  if (send(sockfd, "QUIT\r\n", 6, 0) == -1) {
    perror("send");
    return 1;
  }

  // Close the socket
  close(sockfd);

  return 0;
}