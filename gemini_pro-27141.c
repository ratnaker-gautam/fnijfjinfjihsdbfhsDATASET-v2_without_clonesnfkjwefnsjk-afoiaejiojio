//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>

#define MAXLINE 4096

int main()
{
  int sockfd, newsockfd, clilen;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[MAXLINE];

  // Creating a TCP Socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
  {
    perror("Socket Creation Failed!");
    exit(EXIT_FAILURE);
  }

  // Building Server Address
  bzero((char *)&serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(7777);

  // Binding Socket to Server Address
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
  {
    perror("Socket Binding Failed!");
    exit(EXIT_FAILURE);
  }

  // Listening on Socket
  if (listen(sockfd, 10) < 0)
  {
    perror("Socket Listening Failed!");
    exit(EXIT_FAILURE);
  }

  // Handling Multiple Client Connections Concurrently
  while (1)
  {
    // Accepting Client Connection
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0)
    {
      perror("Client Connection Accept Failed!");
      continue;
    }

    // Forking to Handle Each Client Separately
    int pid = fork();
    if (pid < 0)
    {
      perror("Fork Failed!");
      close(newsockfd);
      continue;
    }
    if (pid == 0)
    {
      // Child Process: Handling Client Communication
      while (1)
      {
        // Reading from Client
        bzero(buffer, MAXLINE);
        read(newsockfd, buffer, MAXLINE);
        if (strcmp(buffer, "exit") == 0)
        {
          printf("Client Disconnected\n");
          break;
        }

        // Processing Client Request
        printf("Received: %s\n", buffer);
        char response[] = "Hello from Server!";
        write(newsockfd, response, strlen(response));
      }
      close(newsockfd);
      exit(EXIT_SUCCESS);
    }
    else
    {
      // Parent Process: Continues to Listen for Connections
      close(newsockfd);
    }
  }

  // Closing Server Socket
  close(sockfd);

  return 0;
}