//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: irregular
#include <stdio.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <string.h>
#include <time.h>

#define LISTEN_PORT 8888

int main()
{
  int sockfd, newsockfd, clilen, sockopts, i, j;
  char buf[1024], message[1024];
  struct sockaddr_in server_addr, client_addr;
  time_t t;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(LISTEN_PORT));
  if (sockfd < 0)
  {
    perror("Socket error");
    exit(1);
  }

  // Set up the server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(LISTEN_PORT);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  // Bind the socket to the port
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
  {
    perror("Bind error");
    exit(1);
  }

  // Listen for clients
  while (1)
  {
    // Accept a client connection
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clilen);
    if (newsockfd < 0)
    {
      perror("Accept error");
      continue;
    }

    // Send a message to the client
    sprintf(message, "Hello, client %d!", client_addr.sin_port);
    send(newsockfd, message, strlen(message), 0);

    // Receive a message from the client
    recv(newsockfd, buf, 1024, 0);
    printf("Client: %s\n", buf);

    // Close the client connection
    close(newsockfd);
  }

  return 0;
}