//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define POP3_PORT 110

int main(int argc, char *argv[])
{
  int sockfd, n;
  char recvline[1024];
  struct sockaddr_in servaddr;

  if (argc != 3) {
    fprintf(stderr,"usage: %s <hostname> <username>\n", argv[0]);
    exit(1);
  }

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(POP3_PORT);

  if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
    perror("inet_pton");
    exit(1);
  }

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    exit(1);
  }

  n = recv(sockfd, recvline, 1024, 0);
  if (n < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s", recvline);

  snprintf(recvline, sizeof(recvline), "USER %s\r\n", argv[2]);
  n = send(sockfd, recvline, strlen(recvline), 0);
  if (n < 0) {
    perror("send");
    exit(1);
  }

  n = recv(sockfd, recvline, 1024, 0);
  if (n < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s", recvline);

  snprintf(recvline, sizeof(recvline), "PASS %s\r\n", argv[3]);
  n = send(sockfd, recvline, strlen(recvline), 0);
  if (n < 0) {
    perror("send");
    exit(1);
  }

  n = recv(sockfd, recvline, 1024, 0);
  if (n < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s", recvline);

  snprintf(recvline, sizeof(recvline), "LIST\r\n");
  n = send(sockfd, recvline, strlen(recvline), 0);
  if (n < 0) {
    perror("send");
    exit(1);
  }

  n = recv(sockfd, recvline, 1024, 0);
  if (n < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s", recvline);

  snprintf(recvline, sizeof(recvline), "RETR 1\r\n");
  n = send(sockfd, recvline, strlen(recvline), 0);
  if (n < 0) {
    perror("send");
    exit(1);
  }

  n = recv(sockfd, recvline, 1024, 0);
  if (n < 0) {
    perror("recv");
    exit(1);
  }
  printf("%s", recvline);

  snprintf(recvline, sizeof(recvline), "QUIT\r\n");
  n = send(sockfd, recvline, strlen(recvline), 0);
  if (n < 0) {
    perror("send");
    exit(1);
  }

  close(sockfd);
  return 0;
}