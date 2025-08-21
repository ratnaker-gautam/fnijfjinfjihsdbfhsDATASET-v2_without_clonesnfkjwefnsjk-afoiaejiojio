//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, clilen;
  char buffer[256];
  struct sockaddr_in serv_addr, cli_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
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

  clilen = sizeof(cli_addr);
  newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
  if (newsockfd < 0) {
    perror("Error accepting connection");
    exit(1);
  }

  while (1) {
    bzero(buffer, 256);
    int n = read(newsockfd, buffer, 255);
    if (n < 0) {
      perror("Error reading from socket");
      exit(1);
    }

    printf("Client: %s\n", buffer);

    bzero(buffer, 256);
    fgets(buffer, 255, stdin);

    n = write(newsockfd, buffer, strlen(buffer));
    if (n < 0) {
      perror("Error writing to socket");
      exit(1);
    }

    int i;
    for (i = 0; i < strlen(buffer); i++) {
      if (buffer[i] == '\n') {
        buffer[i] = '\0';
      }
    }

    if (strcmp(buffer, "bye") == 0) {
      break;
    }
  }

  close(newsockfd);
  close(sockfd);

  return 0;
}