//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: shape shifting
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  int sockfd;
  struct sockaddr_in servaddr;
  char buffer[1024];
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(25);
  inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr);
  connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
  // Greeting
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("Server: %s", buffer);
  // HELO
  snprintf(buffer, sizeof(buffer), "HELO mail.example.com\r\n");
  send(sockfd, buffer, strlen(buffer), 0);
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("Server: %s", buffer);
  // MAIL FROM
  snprintf(buffer, sizeof(buffer), "MAIL FROM: <sender@example.com>\r\n");
  send(sockfd, buffer, strlen(buffer), 0);
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("Server: %s", buffer);
  // RCPT TO
  snprintf(buffer, sizeof(buffer), "RCPT TO: <recipient@example.com>\r\n");
  send(sockfd, buffer, strlen(buffer), 0);
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("Server: %s", buffer);
  // DATA
  snprintf(buffer, sizeof(buffer), "DATA\r\n");
  send(sockfd, buffer, strlen(buffer), 0);
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("Server: %s", buffer);
  // Email body
  snprintf(buffer, sizeof(buffer), "Subject: Test email\r\n\r\nThis is a test email.\r\n.\r\n");
  send(sockfd, buffer, strlen(buffer), 0);
  // QUIT
  snprintf(buffer, sizeof(buffer), "QUIT\r\n");
  send(sockfd, buffer, strlen(buffer), 0);
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("Server: %s", buffer);
  close(sockfd);
  return 0;
}