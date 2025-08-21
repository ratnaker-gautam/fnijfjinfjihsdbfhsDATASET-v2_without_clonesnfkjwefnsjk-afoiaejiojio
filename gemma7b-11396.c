//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: ephemeral
#include <stdio.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#define SERVER_PORT 8080

int main() {
  int sockfd, newsockfd, clientlen, i;
  struct sockaddr_in server_addr, client_addr;
  char buffer[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SERVER_PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

  while (1) {
    clientlen = sizeof(client_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);

    if (newsockfd < 0) {
      perror("Error accepting connection");
      continue;
    }

    printf("Client connected: %s\n", inet_ntoa(client_addr.sin_addr));

    for (i = 0; i < 10; i++) {
      write(newsockfd, "Ping!", 5);
      sleep(1);
      read(newsockfd, buffer, 1024);
      printf("Client response: %s\n", buffer);
    }

    close(newsockfd);
  }

  close(sockfd);

  return 0;
}