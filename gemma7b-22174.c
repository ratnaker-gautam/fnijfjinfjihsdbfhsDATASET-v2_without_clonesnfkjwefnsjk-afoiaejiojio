//Gemma-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define MAX_CONNECTIONS 5
#define BUFFER_SIZE 1024

int main()
{
  int serverSockfd, clientSockfd, newClientSockfd;
  struct sockaddr_in serverAddr, clientAddr;
  char buffer[BUFFER_SIZE];
  time_t currentTime;
  int connectionCount = 0;

  // Bind the server socket to a port
  serverSockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
  if (serverSockfd == -1)
  {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for client connections
  listen(serverSockfd, MAX_CONNECTIONS);

  // Loop to handle client connections
  while (1)
  {
    // Accept a client connection
    clientSockfd = accept(serverSockfd, (struct sockaddr *)&clientAddr, NULL);
    if (clientSockfd == -1)
    {
      perror("Error accepting connection");
      continue;
    }

    // Increment the connection count
    connectionCount++;

    // Get the current time
    currentTime = time(NULL);

    // Send a welcome message to the client
    sprintf(buffer, "Welcome to the uptime monitor, client %d!", connectionCount);
    send(clientSockfd, buffer, strlen(buffer), 0);

    // Receive data from the client
    recv(clientSockfd, buffer, BUFFER_SIZE, 0);

    // Send a response to the client
    sprintf(buffer, "Current time: %s", asctime(localtime(&currentTime)));
    send(clientSockfd, buffer, strlen(buffer), 0);

    // Close the client connection
    close(clientSockfd);
  }

  return 0;
}