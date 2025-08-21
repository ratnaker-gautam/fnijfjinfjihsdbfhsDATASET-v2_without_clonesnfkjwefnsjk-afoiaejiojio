//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21

int main(int argc, char *argv[]) {
  if (argc < 3) {
    printf("usage: %s <ip> <file>\n", argv[0]);
    return 1;
  }

  char *ip = argv[1];
  char *file = argv[2];

  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return 1;
  }

  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  if (inet_pton(AF_INET, ip, &servaddr.sin_addr) <= 0) {
    perror("inet_pton");
    return 1;
  }

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    return 1;
  }

  char buf[1024];

  // send USER command
  snprintf(buf, sizeof(buf), "USER anonymous\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return 1;
  }

  // receive response
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return 1;
  }

  // send PASS command
  snprintf(buf, sizeof(buf), "PASS example@example.com\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return 1;
  }

  // receive response
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return 1;
  }

  // send TYPE command
  snprintf(buf, sizeof(buf), "TYPE I\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return 1;
  }

  // receive response
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return 1;
  }

  // send RETR command
  snprintf(buf, sizeof(buf), "RETR %s\r\n", file);
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    return 1;
  }

  // receive response
  if (recv(sockfd, buf, sizeof(buf), 0) < 0) {
    perror("recv");
    return 1;
  }

  // open file for writing
  FILE *fp = fopen(file, "wb");
  if (fp == NULL) {
    perror("fopen");
    return 1;
  }

  // receive data
  while (1) {
    int n = recv(sockfd, buf, sizeof(buf), 0);
    if (n <= 0) {
      break;
    }
    fwrite(buf, 1, n, fp);
  }

  // close file
  fclose(fp);

  // close socket
  close(sockfd);

  return 0;
}