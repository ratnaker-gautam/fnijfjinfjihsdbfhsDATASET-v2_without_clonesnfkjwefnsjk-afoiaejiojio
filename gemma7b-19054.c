//Gemma-7B DATASET v1.0 Category: Chat server ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main() {
  int sockfd, newsockfd, clientfd[MAX_CLIENTS], i, n;
  char msg[256], username[256];

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
  if (sockfd < 0) {
    perror("Error creating socket");
    return 1;
  }

  // Bind the socket to a port
  struct sockaddr_in serv_addr;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(8080);
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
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

    // Get the client's username
    recv(newsockfd, username, 256, 0);

    // Send a welcome message to the client
    sprintf(msg, "Welcome, %s!", username);
    send(newsockfd, msg, strlen(msg), 0);

    // Handle client communication
    while (1) {
      // Receive a message from the client
      recv(newsockfd, msg, 256, 0);

      // Check if the client has sent a quit message
      if (strcmp(msg, "quit") == 0) {
        break;
      }

      // Broadcast the message to other clients
      for (i = 0; i < MAX_CLIENTS; i++) {
        if (clientfd[i] != newsockfd) {
          send(clientfd[i], msg, strlen(msg), 0);
        }
      }

      // Send a confirmation message to the client
      sprintf(msg, "Message received from %s: %s", username, msg);
      send(newsockfd, msg, strlen(msg), 0);
    }

    // Close the client's socket
    close(newsockfd);
  }

  return 0;
}