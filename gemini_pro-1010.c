//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, portno;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[256];
  int n;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error opening socket");
    return 1;
  }

  bzero((char *)&serv_addr, sizeof(serv_addr));
  portno = PORT;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(portno);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error on binding");
    return 1;
  }

  listen(sockfd, 5);

  while (1) {
    socklen_t clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("Error on accept");
      continue;
    }

    bzero(buffer, 256);
    n = read(newsockfd, buffer, 255);
    if (n < 0) {
      perror("Error reading from socket");
      continue;
    }

    printf("Client: %s\n", buffer);

    bzero(buffer, 256);
    sprintf(buffer, "Hello, %s!", buffer);
    n = write(newsockfd, buffer, strlen(buffer));
    if (n < 0) {
      perror("Error writing to socket");
      continue;
    }

    close(newsockfd);
  }

  close(sockfd);
  return 0;
}