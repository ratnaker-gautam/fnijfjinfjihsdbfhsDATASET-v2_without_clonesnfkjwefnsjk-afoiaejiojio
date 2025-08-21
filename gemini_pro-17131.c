//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 9000
#define BUFFER_SIZE 1024

int main()
{
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0)
  {
    perror("socket");
    exit(1);
  }

  // Bind the socket to the port
  struct sockaddr_in serv_addr;
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
  {
    perror("bind");
    exit(1);
  }

  // Listen for connections
  if (listen(sockfd, 5) < 0)
  {
    perror("listen");
    exit(1);
  }

  // Accept a connection
  struct sockaddr_in client_addr;
  socklen_t client_len = sizeof(client_addr);
  int newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
  if (newsockfd < 0)
  {
    perror("accept");
    exit(1);
  }

  // Send a message to the client
  char buffer[BUFFER_SIZE];
  strcpy(buffer, "Hello, world!");
  if (send(newsockfd, buffer, strlen(buffer), 0) < 0)
  {
    perror("send");
    exit(1);
  }

  // Receive a message from the client
  memset(buffer, 0, BUFFER_SIZE);
  if (recv(newsockfd, buffer, BUFFER_SIZE, 0) < 0)
  {
    perror("recv");
    exit(1);
  }

  // Print the message from the client
  printf("Received message from client: %s\n", buffer);

  // Close the connection
  close(newsockfd);
  close(sockfd);

  return 0;
}