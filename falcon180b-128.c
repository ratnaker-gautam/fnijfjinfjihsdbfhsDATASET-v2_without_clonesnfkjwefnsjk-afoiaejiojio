//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: asynchronous
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<unistd.h>
#include<string.h>
#include<ctype.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<netdb.h>

#define PORT "8080"
#define BUFFER_SIZE 1024

int main()
{
  int sockfd, newsockfd, len;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[BUFFER_SIZE];
  char *message = "Welcome to the space adventure!\n";

  sockfd = socket(AF_INET, SOCK_STREAM, 0);

  if (sockfd == -1)
  {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  puts("Socket created");

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(atoi(PORT));

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
  {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  puts("Bind successful");

  listen(sockfd, 5);

  puts("Waiting for connections...");

  len = sizeof(cli_addr);

  newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&len);

  if (newsockfd < 0)
  {
    perror("accept failed");
    exit(EXIT_FAILURE);
  }

  puts("Connection accepted");

  send(newsockfd, message, strlen(message), 0);

  while (1)
  {
    memset(buffer, 0, BUFFER_SIZE);

    recv(newsockfd, buffer, BUFFER_SIZE, 0);

    if (strcmp(buffer, "exit\n") == 0)
    {
      break;
    }

    send(newsockfd, buffer, strlen(buffer), 0);
  }

  close(newsockfd);
  close(sockfd);

  return 0;
}