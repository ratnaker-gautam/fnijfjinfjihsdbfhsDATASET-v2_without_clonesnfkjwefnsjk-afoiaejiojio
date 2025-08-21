//Gemma-7B DATASET v1.0 Category: Chat server ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main() {
  int sockfd, newsockfd, clientfd[MAX_CLIENTS], i, j, port = 8080;
  char buffer[1024], msg[1024], username[25], filename[25];

  // Socket setup
  sockfd = socket(AF_INET, SOCK_STREAM, htons(port));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Listening for clients
  for (i = 0; i < MAX_CLIENTS; i++) {
    newsockfd = accept(sockfd, NULL, NULL);
    if (newsockfd < 0) {
      perror("Error accepting client");
      continue;
    }

    // Client information
    clientfd[i] = newsockfd;
    memset(username, 0, 25);
    memset(filename, 0, 25);

    // Get client username and filename
    recv(clientfd[i], username, 25, 0);
    recv(clientfd[i], filename, 25, 0);

    // Broadcast message to all clients
    for (j = 0; j < MAX_CLIENTS; j++) {
      if (clientfd[j] != clientfd[i]) {
        send(clientfd[j], username, 25, 0);
        send(clientfd[j], filename, 25, 0);
        send(clientfd[j], msg, 1024, 0);
      }
    }

    // Close client connection
    close(clientfd[i]);
  }

  return 0;
}