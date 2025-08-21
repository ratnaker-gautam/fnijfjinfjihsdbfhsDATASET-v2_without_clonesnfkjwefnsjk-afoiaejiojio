//Gemma-7B DATASET v1.0 Category: Chat server ; Style: lively
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_CLIENTS 50

int main() {
  int sockfd, newsockfd, client_fd[MAX_CLIENTS], i = 0, num_clients = 0;
  char buffer[1024];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
  if (sockfd < 0) {
    perror("Error creating socket");
    return 1;
  }

  // Bind the socket
  struct sockaddr_in my_addr;
  my_addr.sin_family = AF_INET;
  my_addr.sin_port = htons(65535);
  if (bind(sockfd, (struct sockaddr *)&my_addr, sizeof(my_addr)) < 0) {
    perror("Error binding socket");
    return 1;
  }

  // Listen for clients
  while (1) {
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0) {
      perror("Error accepting client");
      continue;
    }

    // Add the client to the list
    client_fd[num_clients] = newsockfd;
    num_clients++;

    // Send a welcome message to the client
    sprintf(buffer, "Welcome to the C Chat Server, %s!", inet_ntoa((struct sockaddr_in *)&my_addr));
    send(client_fd[num_clients - 1], buffer, strlen(buffer), 0);

    // Listen for client messages
    while (1) {
      memset(buffer, 0, 1024);
      recv(client_fd[num_clients - 1], buffer, 1024, 0);

      // Broadcast the message to all clients
      for (i = 0; i < num_clients; i++) {
        if (client_fd[i] != client_fd[num_clients - 1]) {
          send(client_fd[i], buffer, strlen(buffer), 0);
        }
      }

      // Check if the client has disconnected
      if (strcmp(buffer, "disconnect") == 0) {
        break;
      }
    }

    // Remove the client from the list
    close(client_fd[num_clients - 1]);
    num_clients--;
  }

  return 0;
}