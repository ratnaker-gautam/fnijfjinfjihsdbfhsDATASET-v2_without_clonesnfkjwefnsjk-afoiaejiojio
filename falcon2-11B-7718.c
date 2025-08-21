//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 110
#define BUFFSIZE 4096

int main(int argc, char **argv) {
  int sockfd, n;
  struct sockaddr_in servaddr;
  char buffer[BUFFSIZE];

  if (argc!= 2) {
    fprintf(stderr, "Usage: %s <host>\n", argv[0]);
    exit(1);
  }

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  servaddr.sin_addr.s_addr = inet_addr(argv[1]);

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    exit(1);
  }

  while (1) {
    n = read(sockfd, buffer, BUFFSIZE);
    if (n <= 0) {
      perror("read");
      exit(1);
    }

    printf("%s", buffer);
  }

  return 0;
}