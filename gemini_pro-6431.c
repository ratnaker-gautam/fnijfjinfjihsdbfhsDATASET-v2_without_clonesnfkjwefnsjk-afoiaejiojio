//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFSIZE 1024

int main() {
  int sockfd, newsockfd, clilen;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[BUFSIZE];
  int n;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  bzero((char *)&serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  listen(sockfd, 5);
  clilen = sizeof(cli_addr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
  if (newsockfd < 0) {
    perror("ERROR on accept");
    exit(1);
  }

  while (1) {
    bzero(buffer, BUFSIZE);
    n = read(newsockfd, buffer, BUFSIZE);
    if (n < 0) {
      perror("ERROR reading from socket");
      exit(1);
    }

    printf("Received: %s", buffer);

    if (strcmp(buffer, "forward") == 0) {
      printf("Moving forward\n");
    } else if (strcmp(buffer, "backward") == 0) {
      printf("Moving backward\n");
    } else if (strcmp(buffer, "left") == 0) {
      printf("Turning left\n");
    } else if (strcmp(buffer, "right") == 0) {
      printf("Turning right\n");
    } else if (strcmp(buffer, "stop") ==
               0) { printf("Stopping\n"); break; } else {
      printf("Invalid command\n");
    }

    bzero(buffer, BUFSIZE);
    n = write(newsockfd, buffer, strlen(buffer));
    if (n < 0) {
      perror("ERROR writing to socket");
      exit(1);
    }
  }

  close(newsockfd);
  close(sockfd);

  return 0;
}