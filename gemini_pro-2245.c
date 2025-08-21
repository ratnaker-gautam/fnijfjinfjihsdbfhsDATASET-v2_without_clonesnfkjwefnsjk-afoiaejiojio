//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Connect to the POP3 server
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(110);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    return 1;
  }

  // Send the USER command
  char buf[1024];
  sprintf(buf, "USER username\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the server's response
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return 1;
  }

  // Send the PASS command
  sprintf(buf, "PASS password\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the server's response
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return 1;
  }

  // Send the STAT command
  sprintf(buf, "STAT\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the server's response
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return 1;
  }

  // Send the LIST command
  sprintf(buf, "LIST\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the server's response
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return 1;
  }

  // Send the RETR command
  sprintf(buf, "RETR 1\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive the server's response
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return 1;
  }

  // Print the email message
  printf("%s", buf);

  // Send the QUIT command
  sprintf(buf, "QUIT\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return 1;
  }

  // Close the connection
  close(sockfd);

  return 0;
}