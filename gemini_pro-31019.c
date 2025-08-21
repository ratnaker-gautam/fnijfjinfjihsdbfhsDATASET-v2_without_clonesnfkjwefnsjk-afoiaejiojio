//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFSIZE 1024
#define BACKLOG 10

int main() {
  int sockfd, newsockfd, clientlen;
  struct sockaddr_in serveraddr, clientaddr;
  char buff[BUFFSIZE];

  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  memset(&serveraddr, 0, sizeof(serveraddr));
  serveraddr.sin_family = AF_INET;
  serveraddr.sin_addr.s_addr = htonl(INADDR_ANY);
  serveraddr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  if (listen(sockfd, BACKLOG) == -1) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  while (1) {
    clientlen = sizeof(clientaddr);
    if ((newsockfd = accept(sockfd, (struct sockaddr *)&clientaddr, &clientlen)) == -1) {
      perror("accept");
      exit(EXIT_FAILURE);
    }

    printf("Connected to %s:%d\n", inet_ntoa(clientaddr.sin_addr), ntohs(clientaddr.sin_port));

    while (1) {
      memset(buff, 0, BUFFSIZE);
      if (recv(newsockfd, buff, BUFFSIZE, 0) <= 0) {
        printf("Client disconnected\n");
        break;
      }

      printf("Received: %s\n", buff);

      if (!strcmp(buff, "exit")) {
        send(newsockfd, "Goodbye!", 8, 0);
        break;
      }

      send(newsockfd, buff, strlen(buff), 0);
    }

    close(newsockfd);
  }

  close(sockfd);
  return 0;
}