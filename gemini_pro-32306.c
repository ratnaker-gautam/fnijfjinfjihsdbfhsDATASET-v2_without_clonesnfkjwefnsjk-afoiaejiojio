//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUF_SIZE 4096

int main() {
  int sockfd;
  struct sockaddr_in servaddr;
  char buf[BUF_SIZE];
  int n;
  int i;
  int total_bytes = 0;
  int start_time;
  int end_time;
  int elapsed_time;
  double speed;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return 1;
  }

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(80);
  servaddr.sin_addr.s_addr = inet_addr("www.google.com");

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    return 1;
  }

  start_time = time(NULL);

  for (i = 0; i < 10; i++) {
    n = read(sockfd, buf, BUF_SIZE);
    if (n < 0) {
      perror("read");
      return 1;
    }
    total_bytes += n;
  }

  end_time = time(NULL);
  elapsed_time = end_time - start_time;
  speed = (double)total_bytes / elapsed_time;

  printf("Speed: %.2f KB/s\n", speed);

  close(sockfd);

  return 0;
}