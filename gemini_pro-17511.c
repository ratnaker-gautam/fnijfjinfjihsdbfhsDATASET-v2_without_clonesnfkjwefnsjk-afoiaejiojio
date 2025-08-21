//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110

int main(int argc, char **argv) {
  int sockfd, n;
  struct sockaddr_in servaddr;
  char buf[1024];

  if (argc != 3) {
    fprintf(stderr, "usage: %s <server> <username>\n", argv[0]);
    exit(1);
  }

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(POP3_PORT);
  if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
    fprintf(stderr, "inet_pton error for %s\n", argv[1]);
    exit(1);
  }

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("connect");
    exit(1);
  }

  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n == -1) {
    perror("recv");
    exit(1);
  }

  printf("%s", buf);

  sprintf(buf, "USER %s\r\n", argv[2]);
  n = send(sockfd, buf, strlen(buf), 0);
  if (n == -1) {
    perror("send");
    exit(1);
  }

  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n == -1) {
    perror("recv");
    exit(1);
  }

  printf("%s", buf);

  sprintf(buf, "PASS \r\n");
  n = send(sockfd, buf, strlen(buf), 0);
  if (n == -1) {
    perror("send");
    exit(1);
  }

  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n == -1) {
    perror("recv");
    exit(1);
  }

  printf("%s", buf);

  sprintf(buf, "STAT\r\n");
  n = send(sockfd, buf, strlen(buf), 0);
  if (n == -1) {
    perror("send");
    exit(1);
  }

  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n == -1) {
    perror("recv");
    exit(1);
  }

  printf("%s", buf);

  sprintf(buf, "RETR 1\r\n");
  n = send(sockfd, buf, strlen(buf), 0);
  if (n == -1) {
    perror("send");
    exit(1);
  }

  n = recv(sockfd, buf, sizeof(buf), 0);
  if (n == -1) {
    perror("recv");
    exit(1);
  }

  printf("%s", buf);

  sprintf(buf, "QUIT\r\n");
  n = send(sockfd, buf, strlen(buf), 0);
  if (n == -1) {
    perror("send");
    exit(1);
  }

  close(sockfd);

  return 0;
}