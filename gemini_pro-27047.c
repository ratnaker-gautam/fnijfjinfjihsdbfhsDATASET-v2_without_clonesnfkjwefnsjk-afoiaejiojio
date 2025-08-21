//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_LINE 1024

int main() {
  int sockfd, newsockfd, clientlen;
  char buffer[MAX_LINE];
  struct sockaddr_in serv_addr, cli_addr;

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
    perror("Error binding socket");
    exit(1);
  }

  listen(sockfd, 5);

  clientlen = sizeof(cli_addr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clientlen);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  while (1) {
    bzero(buffer, MAX_LINE);
    read(newsockfd, buffer, MAX_LINE);
    if (strcmp(buffer, "exit") == 0) {
      break;
    }
    printf("Received: %s", buffer);
    bzero(buffer, MAX_LINE);
    fgets(buffer, MAX_LINE, stdin);
    write(newsockfd, buffer, strlen(buffer));
  }

  close(newsockfd);
  close(sockfd);

  return 0;
}