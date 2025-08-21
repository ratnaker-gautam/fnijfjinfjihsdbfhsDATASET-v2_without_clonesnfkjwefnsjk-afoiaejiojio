//Gemma-7B DATASET v1.0 Category: Chat server ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_CLIENTS 10

int main()
{
  int sockfd, clientfd, newsockfd;
  struct sockaddr_in servaddr, cliaddr;
  char buffer[1024];

  sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(8080);
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);

  bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));

  while (1)
  {
    newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, NULL);

    if (newsockfd < 0)
    {
      perror("Error accepting connection");
      continue;
    }

    printf("Client connected: %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

    memset(buffer, 0, 1024);

    // Receive message from client
    recv(newsockfd, buffer, 1024, 0);

    // Print message to server console
    printf("Client: %s\n", buffer);

    // Send message to client
    strcpy(buffer, "Hello, client!");
    send(newsockfd, buffer, strlen(buffer) + 1, 0);

    // Close connection
    close(newsockfd);
  }

  return 0;
}