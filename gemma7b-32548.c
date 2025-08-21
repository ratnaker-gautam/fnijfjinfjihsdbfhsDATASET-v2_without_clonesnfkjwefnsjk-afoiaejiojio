//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_CLIENT_CONN 10

int main() {
  int sockfd, newsockfd, client_len, i;
  char buffer[1024];
  struct sockaddr_in server_addr, client_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
  if (sockfd == -1) {
    perror("Error creating socket");
    exit(1);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("Error binding socket");
    exit(1);
  }

  listen(sockfd, MAX_CLIENT_CONN);

  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (newsockfd == -1) {
      perror("Error accepting connection");
      continue;
    }

    printf("Client connected: %s:%d\n", inet_ntoa(client_addr.sin_addr), client_addr.sin_port);

    for (i = 0; i < client_len; i++) {
      buffer[i] = '\0';
    }

    read(newsockfd, buffer, client_len);
    printf("Client message: %s\n", buffer);

    write(newsockfd, buffer, client_len);

    close(newsockfd);
  }

  close(sockfd);

  return 0;
}