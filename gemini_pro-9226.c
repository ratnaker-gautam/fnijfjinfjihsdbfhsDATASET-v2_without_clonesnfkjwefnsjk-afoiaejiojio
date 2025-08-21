//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT "110"
#define MAXLINE 1024

int main(int argc, char *argv[])
{
  int sockfd, n;
  char recvline[MAXLINE + 1];
  struct sockaddr_in servaddr;

  if (argc != 3) {
    fprintf(stderr, "usage: %s <hostname> <username>\n", argv[0]);
    exit(1);
  }

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(atoi(POP3_PORT));
  if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
    fprintf(stderr, "inet_pton error for %s\n", argv[1]);
    exit(1);
  }

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    exit(1);
  }

  n = recv(sockfd, recvline, MAXLINE, 0);
  if (n < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s", recvline);

  sprintf(recvline, "USER %s\r\n", argv[2]);
  n = send(sockfd, recvline, strlen(recvline), 0);
  if (n < 0) {
    perror("send");
    exit(1);
  }

  n = recv(sockfd, recvline, MAXLINE, 0);
  if (n < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s", recvline);

  sprintf(recvline, "PASS %s\r\n", argv[3]);
  n = send(sockfd, recvline, strlen(recvline), 0);
  if (n < 0) {
    perror("send");
    exit(1);
  }

  n = recv(sockfd, recvline, MAXLINE, 0);
  if (n < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s", recvline);

  sprintf(recvline, "LIST\r\n");
  n = send(sockfd, recvline, strlen(recvline), 0);
  if (n < 0) {
    perror("send");
    exit(1);
  }

  while ((n = recv(sockfd, recvline, MAXLINE, 0)) > 0) {
    printf("%s", recvline);
  }

  if (n < 0) {
    perror("recv");
    exit(1);
  }

  sprintf(recvline, "QUIT\r\n");
  n = send(sockfd, recvline, strlen(recvline), 0);
  if (n < 0) {
    perror("send");
    exit(1);
  }

  close(sockfd);
  return 0;
}