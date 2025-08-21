//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main()
{
  int sockfd, newsockfd, retval;
  socklen_t clilen;
  char buffer[256];
  struct sockaddr_in serv_addr, cli_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  bzero((char *) &serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  listen(sockfd, 5);
  clilen = sizeof(cli_addr);

  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("accept");
      exit(EXIT_FAILURE);
    }

    bzero(buffer, 256);
    retval = read(newsockfd, buffer, 255);
    if (retval < 0) {
      perror("read");
      exit(EXIT_FAILURE);
    }

    printf("Received message: %s\n", buffer);
    bzero(buffer, 256);
    strcpy(buffer, "Thou art welcome, fair traveler.\n");
    retval = write(newsockfd, buffer, strlen(buffer));
    if (retval < 0) {
      perror("write");
      exit(EXIT_FAILURE);
    }

    close(newsockfd);
  }

  close(sockfd);
  return 0;
}