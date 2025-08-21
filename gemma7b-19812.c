//Gemma-7B DATASET v1.0 Category: Building a SMTP Client ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT 25

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in servaddr, cliaddr;
  char buffer[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
  if (sockfd < 0) {
    perror("Error opening socket");
    exit(1);
  }

  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(PORT);
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  printf("Client connected: %s:%d\n", inet_ntop(AF_INET, &cliaddr.sin_addr, buffer, sizeof(buffer)), ntohs(cliaddr.sin_port));

  while (1) {
    int nread = read(newsockfd, buffer, 1024);
    if (nread < 0) {
      perror("Error reading from socket");
      exit(1);
    }

    if (nread == 0) {
      break;
    }

    printf("Received: %s\n", buffer);

    int nwrite = write(newsockfd, buffer, nread);
    if (nwrite < 0) {
      perror("Error writing to socket");
      exit(1);
    }
  }

  close(newsockfd);
  close(sockfd);

  return 0;
}