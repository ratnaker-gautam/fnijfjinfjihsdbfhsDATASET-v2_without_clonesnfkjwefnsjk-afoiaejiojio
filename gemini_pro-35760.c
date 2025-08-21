//GEMINI-pro DATASET v1.0 Category: Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>

#define PORT 8080

typedef struct {
  int id;
  char name[32];
  int x;
  int y;
} player_t;

int main() {
  int sockfd, newsockfd, clientlen;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[256];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error opening socket");
    exit(1);
  }

  bzero((char *)&serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error on binding");
    exit(1);
  }

  listen(sockfd, 5);

  clientlen = sizeof(cli_addr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clientlen);
  if (newsockfd < 0) {
    perror("Error on accept");
    exit(1);
  }

  while (1) {
    bzero(buffer, 256);
    read(newsockfd, buffer, 255);
    if (strcmp(buffer, "quit") == 0) {
      break;
    }
    printf("Received: %s\n", buffer);
    bzero(buffer, 256);
    strcpy(buffer, "Hello from the server");
    write(newsockfd, buffer, strlen(buffer));
  }

  close(newsockfd);
  close(sockfd);

  return 0;
}