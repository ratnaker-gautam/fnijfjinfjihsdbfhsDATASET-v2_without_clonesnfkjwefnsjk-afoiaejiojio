//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <sys/time.h>
#include <unistd.h>

#define PORT 6666

int main() {
  int sockfd, newsockfd, maxfd;
  fd_set readfds;
  struct sockaddr_in serv_addr, cli_addr;
  socklen_t clilen;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  listen(sockfd, 5);

  maxfd = sockfd;

  while (1) {
    FD_ZERO(&readfds);
    FD_SET(sockfd, &readfds);

    struct timeval tv;
    tv.tv_sec = 1;
    tv.tv_usec = 0;

    if (select(maxfd + 1, &readfds, NULL, NULL, &tv) < 0) {
      perror("select");
      exit(EXIT_FAILURE);
    }

    if (FD_ISSET(sockfd, &readfds)) {
      clilen = sizeof(cli_addr);
      newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
      if (newsockfd < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
      }
      else {
        printf("New connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
        FD_SET(newsockfd, &readfds);
        if (newsockfd > maxfd) {
          maxfd = newsockfd;
        }
      }
    }

    for (int i = 0; i <= maxfd; i++) {
      if (FD_ISSET(i, &readfds) && i != sockfd) {
        char buffer[256];
        int n = read(i, buffer, sizeof(buffer));
        if (n < 0) {
          perror("read");
          exit(EXIT_FAILURE);
        }
        else if (n == 0) {
          printf("Client %d has disconnected\n", i);
          close(i);
          FD_CLR(i, &readfds);
        }
        else {
          buffer[n] = '\0';
          printf("Client %d: %s\n", i, buffer);
          write(i, buffer, n);
        }
      }
    }
  }

  return 0;
}