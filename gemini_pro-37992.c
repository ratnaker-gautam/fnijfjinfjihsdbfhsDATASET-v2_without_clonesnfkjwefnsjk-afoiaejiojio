//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: Alan Turing
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>

#define PORT 80
#define MAX_BUF_SIZE 1024

int main(int argc, char *argv[]) {
  struct sockaddr_in server_addr;
  int sockfd;
  char buf[MAX_BUF_SIZE];
  char *host;
  int ret;

  if (argc < 2) {
    printf("Usage: %s <host>\n", argv[0]);
    return 1;
  }

  host = argv[1];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return 1;
  }

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = inet_addr(host);

  ret = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
  if (ret < 0) {
    perror("connect");
    return 1;
  }

  while (1) {
    memset(buf, 0, sizeof(buf));
    ret = read(sockfd, buf, MAX_BUF_SIZE);
    if (ret < 0) {
      perror("read");
      break;
    }

    if (ret == 0) {
      printf("Connection closed by server\n");
      break;
    }

    printf("%s\n", buf);
  }

  close(sockfd);

  return 0;
}