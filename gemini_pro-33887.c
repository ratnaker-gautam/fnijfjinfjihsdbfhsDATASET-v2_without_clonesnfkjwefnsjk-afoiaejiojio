//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_LINE 1024

int main(int argc, char *argv[]) {
  int sockfd, n;
  char sendline[MAX_LINE], recvline[MAX_LINE];
  struct sockaddr_in servaddr;

  if (argc != 4) {
    fprintf(stderr, "usage: %s <hostname> <from> <to>\n", argv[0]);
    exit(1);
  }

  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    exit(1);
  }

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(25);
  if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
    perror("inet_pton");
    exit(1);
  }

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    exit(1);
  }

  snprintf(sendline, MAX_LINE, "EHLO %s\r\n", argv[1]);
  if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
    perror("send");
    exit(1);
  }

  while (n = recv(sockfd, recvline, MAX_LINE, 0) > 0) {
    recvline[n] = '\0';
    printf("%s", recvline);
  }

  snprintf(sendline, MAX_LINE, "MAIL FROM: <%s>\r\n", argv[2]);
  if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
    perror("send");
    exit(1);
  }

  while (n = recv(sockfd, recvline, MAX_LINE, 0) > 0) {
    recvline[n] = '\0';
    printf("%s", recvline);
  }

  snprintf(sendline, MAX_LINE, "RCPT TO: <%s>\r\n", argv[3]);
  if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
    perror("send");
    exit(1);
  }

  while (n = recv(sockfd, recvline, MAX_LINE, 0) > 0) {
    recvline[n] = '\0';
    printf("%s", recvline);
  }

  snprintf(sendline, MAX_LINE, "DATA\r\n");
  if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
    perror("send");
    exit(1);
  }

  while (n = recv(sockfd, recvline, MAX_LINE, 0) > 0) {
    recvline[n] = '\0';
    printf("%s", recvline);
  }

  strcpy(sendline, "Subject: Simple SMTP Test\r\n");
  if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
    perror("send");
    exit(1);
  }

  strcpy(sendline, "From: <me@example.com>\r\n");
  if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
    perror("send");
    exit(1);
  }

  strcpy(sendline, "To: <you@example.com>\r\n");
  if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
    perror("send");
    exit(1);
  }

  strcpy(sendline, "\r\nThis is a simple test.\r\n.\r\n");
  if (send(sockfd, sendline, strlen(sendline), 0) < 0) {
    perror("send");
    exit(1);
  }

  while (n = recv(sockfd, recvline, MAX_LINE, 0) > 0) {
    recvline[n] = '\0';
    printf("%s", recvline);
  }

  close(sockfd);
  return 0;
}