//Code Llama-13B DATASET v1.0 Category: Drone Remote Control ; Style: systematic
/*
 * Drone Remote Control Example Program
 */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080
#define MAXBUF 1024

int main() {
  int sockfd, newsockfd, pid;
  socklen_t clilen;
  char buffer[MAXBUF];
  struct sockaddr_in serv_addr, cli_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  bzero((char *) &serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  listen(sockfd, 5);
  clilen = sizeof(cli_addr);

  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("ERROR on accept");
      exit(1);
    }

    pid = fork();
    if (pid < 0) {
      perror("ERROR on fork");
      exit(1);
    }

    if (pid == 0) {
      close(sockfd);
      while (1) {
        bzero(buffer, MAXBUF);
        read(newsockfd, buffer, MAXBUF);
        printf("Received: %s\n", buffer);
        if (strcmp(buffer, "quit") == 0) {
          break;
        }
        write(newsockfd, buffer, strlen(buffer));
      }
      close(newsockfd);
      exit(0);
    } else {
      close(newsockfd);
    }
  }

  return 0;
}