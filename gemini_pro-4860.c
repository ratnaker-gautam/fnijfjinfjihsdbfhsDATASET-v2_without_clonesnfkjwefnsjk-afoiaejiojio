//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, clientlen;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[256];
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
  clientlen = sizeof(cli_addr);

  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clientlen);
    if (newsockfd < 0) {
      perror("ERROR on accept");
      exit(1);
    }

    pid_t childpid = fork();
    if (childpid == 0) {
      close(sockfd);

      while (1) {
        bzero(buffer, 256);
        n = read(newsockfd, buffer, 255);
        if (n < 0) {
          perror("ERROR reading from socket");
          exit(1);
        }
        printf("Client: %s\n", buffer);

        bzero(buffer, 256);
        fgets(buffer, 255, stdin);

        n = write(newsockfd, buffer, strlen(buffer));
        if (n < 0) {
          perror("ERROR writing to socket");
          exit(1);
        }

        if (strncmp("bye", buffer, 3) == 0) {
          break;
        }
      }

      close(newsockfd);
      exit(0);
    } else {
      close(newsockfd);
    }
  }

  return 0;
}