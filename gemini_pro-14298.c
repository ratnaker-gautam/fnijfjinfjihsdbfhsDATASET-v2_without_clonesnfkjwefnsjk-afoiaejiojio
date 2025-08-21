//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 25

int main() {
  int sockfd;
  struct sockaddr_in servaddr;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set the server address
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);

  // Connect to the server
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("connect");
    exit(EXIT_FAILURE);
  }

  // Send a HELO command
  char *helo = "HELO localhost\r\n";
  if (send(sockfd, helo, strlen(helo), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the server's response
  char buf[1024];
  int n;
  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n == -1) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Print the server's response
  printf("%s", buf);

  // Send a MAIL FROM command
  char *mailfrom = "MAIL FROM: <sender@localhost>\r\n";
  if (send(sockfd, mailfrom, strlen(mailfrom), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the server's response
  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n == -1) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Print the server's response
  printf("%s", buf);

  // Send a RCPT TO command
  char *rcptto = "RCPT TO: <recipient@localhost>\r\n";
  if (send(sockfd, rcptto, strlen(rcptto), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the server's response
  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n == -1) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Print the server's response
  printf("%s", buf);

  // Send a DATA command
  char *data = "DATA\r\n";
  if (send(sockfd, data, strlen(data), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the server's response
  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n == -1) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Print the server's response
  printf("%s", buf);

  // Send the email body
  char *body = "This is the email body.\r\n";
  if (send(sockfd, body, strlen(body), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Send a dot to terminate the email body
  char *dot = ".\r\n";
  if (send(sockfd, dot, strlen(dot), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the server's response
  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n == -1) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Print the server's response
  printf("%s", buf);

  // Send a QUIT command
  char *quit = "QUIT\r\n";
  if (send(sockfd, quit, strlen(quit), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Close the socket
  close(sockfd);

  return 0;
}