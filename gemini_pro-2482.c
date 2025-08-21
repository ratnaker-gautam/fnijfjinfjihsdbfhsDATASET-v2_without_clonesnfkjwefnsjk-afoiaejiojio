//GEMINI-pro DATASET v1.0 Category: Audio processing ; Style: distributed
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main(int argc, char **argv) {
  int sockfd, newsockfd, len;
  struct sockaddr_in servaddr, cliaddr;
  char buffer[1024];

  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  if (listen(sockfd, 5) < 0) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  while (1) {
    if ((newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len)) < 0) {
      perror("accept");
      exit(EXIT_FAILURE);
    }

    while (1) {
      bzero(buffer, 1024);
      if (read(newsockfd, buffer, 1023) <= 0) {
        perror("read");
        exit(EXIT_FAILURE);
      }

      printf("Received: %s", buffer);

      bzero(buffer, 1024);
      if (write(newsockfd, buffer, 1023) <= 0) {
        perror("write");
        exit(EXIT_FAILURE);
      }
    }
  }

  close(sockfd);
  return 0;
}