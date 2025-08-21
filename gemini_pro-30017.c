//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAXLINE 1024
#define POP3_PORT 110

int main(int argc, char **argv)
{
  int s, n;
  char buf[MAXLINE];
  struct sockaddr_in servaddr;

  if (argc != 3) {
    fprintf(stderr, "usage: %s <server> <username>\n", argv[0]);
    exit(1);
  }

  s = socket(AF_INET, SOCK_STREAM, 0);
  if (s < 0) {
    perror("socket");
    exit(1);
  }

  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(POP3_PORT);
  if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
    fprintf(stderr, "inet_pton error for %s\n", argv[1]);
    exit(1);
  }

  if (connect(s, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    exit(1);
  }

  n = recv(s, buf, MAXLINE, 0);
  if (n < 0) {
    perror("recv");
    exit(1);
  }

  if (strncmp(buf, "+OK", 3) != 0) {
    fprintf(stderr, "Unexpected response from server: %s\n", buf);
    exit(1);
  }

  snprintf(buf, MAXLINE, "USER %s\r\n", argv[2]);
  n = send(s, buf, strlen(buf), 0);
  if (n < 0) {
    perror("send");
    exit(1);
  }

  n = recv(s, buf, MAXLINE, 0);
  if (n < 0) {
    perror("recv");
    exit(1);
  }

  if (strncmp(buf, "+OK", 3) != 0) {
    fprintf(stderr, "Unexpected response from server: %s\n", buf);
    exit(1);
  }

  while (1) {
    n = recv(s, buf, MAXLINE, 0);
    if (n < 0) {
      perror("recv");
      exit(1);
    }

    if (strncmp(buf, ".", 1) == 0) {
      break;
    }

    printf("%s", buf);
  }

  close(s);
  return 0;
}