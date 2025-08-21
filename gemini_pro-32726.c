//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 25

int main() {
  char *server = "smtp.example.com";
  char *user = "username";
  char *password = "password";
  char *from = "sender@example.com";
  char *to = "receiver@example.com";
  char *subject = "Test Email";
  char *body = "Hello, world!";

  int sockfd;
  struct sockaddr_in servaddr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return 1;
  }

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  servaddr.sin_addr.s_addr = inet_addr(server);

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    return 1;
  }

  char buffer[1024];

  // Receive server greeting
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("%s", buffer);

  // Send HELO
  snprintf(buffer, sizeof(buffer), "HELO %s\r\n", server);
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("%s", buffer);

  // Send AUTH LOGIN
  snprintf(buffer, sizeof(buffer), "AUTH LOGIN\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("%s", buffer);

  // Send username
  snprintf(buffer, sizeof(buffer), "%s\r\n", user);
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("%s", buffer);

  // Send password
  snprintf(buffer, sizeof(buffer), "%s\r\n", password);
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("%s", buffer);

  // Send MAIL FROM
  snprintf(buffer, sizeof(buffer), "MAIL FROM: <%s>\r\n", from);
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("%s", buffer);

  // Send RCPT TO
  snprintf(buffer, sizeof(buffer), "RCPT TO: <%s>\r\n", to);
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("%s", buffer);

  // Send DATA
  snprintf(buffer, sizeof(buffer), "DATA\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("%s", buffer);

  // Send email content
  snprintf(buffer, sizeof(buffer), "Subject: %s\r\n\r\n%s\r\n.\r\n", subject, body);
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("%s", buffer);

  // Send QUIT
  snprintf(buffer, sizeof(buffer), "QUIT\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // Receive server response
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }
  printf("%s", buffer);

  close(sockfd);

  return 0;
}