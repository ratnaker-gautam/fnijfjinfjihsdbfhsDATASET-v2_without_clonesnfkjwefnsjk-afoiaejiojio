//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <signal.h>

#define PORT 8080
#define BUF_SIZE 1024

volatile sig_atomic_t running = 1;

void sigint_handler(int signum) {
  running = 0;
}

int main() {
  int sockfd, newsockfd, read_bytes;
  struct sockaddr_in serv_addr, cli_addr;
  socklen_t clilen;
  char buffer[BUF_SIZE];

  signal(SIGINT, sigint_handler);

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return 1;
  }

  bzero((char *) &serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind");
    return 1;
  }

  listen(sockfd, 5);

  while (running) {
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("accept");
    }

    while ((read_bytes = read(newsockfd, buffer, BUF_SIZE)) > 0) {
      write(newsockfd, buffer, read_bytes);
    }

    close(newsockfd);
  }

  close(sockfd);

  return 0;
}