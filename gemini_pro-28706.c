//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 143

int main() {
  int sockfd, n;
  struct sockaddr_in serv_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return -1;
  }

  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
  serv_addr.sin_port = htons(PORT);

  if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("connect");
    return -1;
  }

  char buf[1024];
  while (1) {
    memset(buf, 0, sizeof(buf));
    printf("Enter command: ");
    fgets(buf, sizeof(buf), stdin);

    n = write(sockfd, buf, strlen(buf));
    if (n < 0) {
      perror("write");
      break;
    }

    memset(buf, 0, sizeof(buf));
    n = read(sockfd, buf, sizeof(buf) - 1);
    if (n < 0) {
      perror("read");
      break;
    }

    printf("%s", buf);
  }

  close(sockfd);

  return 0;
}