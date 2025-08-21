//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  int sockfd, portno;
  struct sockaddr_in serv_addr;
  char buffer[256];
  char *host = "smtp.example.com";

  portno = 587;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(portno);
  serv_addr.sin_addr.s_addr = inet_addr(host);

  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR connecting");
    exit(1);
  }

  memset(buffer, 0, sizeof(buffer));
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("%s", buffer);

  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, "EHLO example.com\r\n");
  send(sockfd, buffer, strlen(buffer), 0);

  memset(buffer, 0, sizeof(buffer));
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("%s", buffer);

  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, "MAIL FROM: <sender@example.com>\r\n");
  send(sockfd, buffer, strlen(buffer), 0);

  memset(buffer, 0, sizeof(buffer));
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("%s", buffer);

  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, "RCPT TO: <recipient@example.com>\r\n");
  send(sockfd, buffer, strlen(buffer), 0);

  memset(buffer, 0, sizeof(buffer));
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("%s", buffer);

  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, "DATA\r\n");
  send(sockfd, buffer, strlen(buffer), 0);

  memset(buffer, 0, sizeof(buffer));
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("%s", buffer);

  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, "This is the email body.\r\n");
  send(sockfd, buffer, strlen(buffer), 0);

  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, ".\r\n");
  send(sockfd, buffer, strlen(buffer), 0);

  memset(buffer, 0, sizeof(buffer));
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("%s", buffer);

  memset(buffer, 0, sizeof(buffer));
  strcpy(buffer, "QUIT\r\n");
  send(sockfd, buffer, strlen(buffer), 0);

  memset(buffer, 0, sizeof(buffer));
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("%s", buffer);

  close(sockfd);

  return 0;
}