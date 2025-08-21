//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netdb.h>

#define SERVER_PORT 8080
#define SERVER_ADDR "localhost"

int main()
{
  int sockfd, newsockfd;
  struct sockaddr_in server_addr, client_addr;
  char buffer[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
  if (sockfd < 0)
  {
    perror("Error creating socket");
    exit(1);
  }

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SERVER_PORT);
  server_addr.sin_addr.s_addr = inet_addr(SERVER_ADDR);

  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
  {
    perror("Error binding socket");
    exit(1);
  }

  while (1)
  {
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0)
    {
      perror("Error accepting connection");
      continue;
    }

    memset(buffer, 0, 1024);
    read(newsockfd, buffer, 1024);

    printf("Client: %s, Message: %s\n", client_addr.sin_addr.s_addr, buffer);

    write(newsockfd, buffer, 1024);
    close(newsockfd);
  }

  close(sockfd);

  return 0;
}