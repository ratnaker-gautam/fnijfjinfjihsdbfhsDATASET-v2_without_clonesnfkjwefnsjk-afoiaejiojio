//Gemma-7B DATASET v1.0 Category: TCP/IP Programming ; Style: Ken Thompson
#include <stdio.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 8080

int main() {

  int sockfd, newsockfd;
  struct sockaddr_in servaddr, cliaddr;
  char buf[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  servaddr.sin_addr.s_addr = INADDR_ANY;

  bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));

  newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);
  if (newsockfd < 0) {
    perror("accept");
    exit(1);
  }

  while (1) {
    int nread = read(newsockfd, buf, 1024);
    if (nread < 0) {
      perror("read");
      exit(1);
    }

    if (nread == 0) {
      break;
    }

    write(newsockfd, buf, nread);
  }

  close(newsockfd);
  close(sockfd);

  return 0;
}