//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25

int main() {
  int sockfd;
  struct sockaddr_in servaddr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  if (inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr) <= 0) {
    perror("inet_pton");
    exit(1);
  }

  if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    exit(1);
  }

  char buffer[1024];
  bzero(buffer, sizeof(buffer));
  strcpy(buffer, "HELO example.com\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  bzero(buffer, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s", buffer);

  bzero(buffer, sizeof(buffer));
  strcpy(buffer, "MAIL FROM: <username@example.com>\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  bzero(buffer, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s", buffer);

  bzero(buffer, sizeof(buffer));
  strcpy(buffer, "RCPT TO: <recipient@example.com>\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  bzero(buffer, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s", buffer);

  bzero(buffer, sizeof(buffer));
  strcpy(buffer, "DATA\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  bzero(buffer, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s", buffer);

  bzero(buffer, sizeof(buffer));
  strcpy(buffer, "Hello world!\r\n.\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    exit(1);
  }

  bzero(buffer, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s", buffer);

  close(sockfd);

  return 0;
}