//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define POP3_PORT 110

int main(int argc, char *argv[]) {
  if (argc < 3) {
    printf("Usage: %s <username> <password>\n", argv[0]);
    return 1;
  }

  char *username = argv[1];
  char *password = argv[2];
  int sockfd;
  struct sockaddr_in servaddr;

  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    return 1;
  }

  memset(&servaddr, 0, sizeof(servaddr));

  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(POP3_PORT);

  if (inet_pton(AF_INET, "localhost", &servaddr.sin_addr) <= 0) {
    perror("inet_pton");
    return 1;
  }

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    return 1;
  }

  char recvbuf[1024];
  int nbytes;

  if ((nbytes = read(sockfd, recvbuf, sizeof(recvbuf) - 1)) < 0) {
    perror("read");
    return 1;
  }

  recvbuf[nbytes] = '\0';

  printf("%s", recvbuf);

  if (send(sockfd, "USER ", strlen("USER "), 0) < 0) {
    perror("send");
    return 1;
  }

  if (send(sockfd, username, strlen(username), 0) < 0) {
    perror("send");
    return 1;
  }

  if (send(sockfd, "\r\n", strlen("\r\n"), 0) < 0) {
    perror("send");
    return 1;
  }

  if ((nbytes = read(sockfd, recvbuf, sizeof(recvbuf) - 1)) < 0) {
    perror("read");
    return 1;
  }

  recvbuf[nbytes] = '\0';

  printf("%s", recvbuf);

  if (send(sockfd, "PASS ", strlen("PASS "), 0) < 0) {
    perror("send");
    return 1;
  }

  if (send(sockfd, password, strlen(password), 0) < 0) {
    perror("send");
    return 1;
  }

  if (send(sockfd, "\r\n", strlen("\r\n"), 0) < 0) {
    perror("send");
    return 1;
  }

  if ((nbytes = read(sockfd, recvbuf, sizeof(recvbuf) - 1)) < 0) {
    perror("read");
    return 1;
  }

  recvbuf[nbytes] = '\0';

  printf("%s", recvbuf);

  if (send(sockfd, "LIST\r\n", strlen("LIST\r\n"), 0) < 0) {
    perror("send");
    return 1;
  }

  while ((nbytes = read(sockfd, recvbuf, sizeof(recvbuf) - 1)) > 0) {
    recvbuf[nbytes] = '\0';
    printf("%s", recvbuf);
  }

  if (send(sockfd, "QUIT\r\n", strlen("QUIT\r\n"), 0) < 0) {
    perror("send");
    return 1;
  }

  if ((nbytes = read(sockfd, recvbuf, sizeof(recvbuf) - 1)) < 0) {
    perror("read");
    return 1;
  }

  recvbuf[nbytes] = '\0';

  printf("%s", recvbuf);

  return 0;
}