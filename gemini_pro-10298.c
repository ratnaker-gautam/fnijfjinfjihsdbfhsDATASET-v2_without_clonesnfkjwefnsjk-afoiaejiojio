//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/time.h>

#define BUFSIZE 1024

int main() {
  int sockfd;
  struct sockaddr_in servaddr;
  char buf[BUFSIZE];
  int n;
  struct timeval start, end;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return 1;
  }

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(80);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    close(sockfd);
    return 1;
  }

  gettimeofday(&start, NULL);

  strcpy(buf, "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\nConnection: close\r\n\r\n");
  n = write(sockfd, buf, strlen(buf));
  if (n < 0) {
    perror("write");
    close(sockfd);
    return 1;
  }

  while ((n = read(sockfd, buf, BUFSIZE)) > 0) {
    // Do nothing
  }

  if (n < 0) {
    perror("read");
    close(sockfd);
    return 1;
  }

  close(sockfd);

  gettimeofday(&end, NULL);

  double elapsed = (end.tv_sec - start.tv_sec) * 1000.0 + (end.tv_usec - start.tv_usec) / 1000.0;

  printf("Elapsed time: %f ms\n", elapsed);

  return 0;
}