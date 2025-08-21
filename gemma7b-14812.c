//Gemma-7B DATASET v1.0 Category: Chat server ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main() {
  int serverSockfd, clientSockfd[MAX_CLIENTS], newClientSockfd, port = 8080, clients = 0;
  char buffer[1024], message[1024], username[256];

  // Socket setup
  serverSockfd = socket(AF_INET, SOCK_STREAM, htons(port));
  bind(serverSockfd, NULL, 0);

  // Listen for clients
  while (1) {
    newClientSockfd = accept(serverSockfd, NULL, NULL);
    clients++;

    // Client information
    memset(username, 0, 256);
    recv(newClientSockfd, username, 256, 0);

    // Welcome message
    sprintf(message, "Welcome, %s!", username);
    send(newClientSockfd, message, strlen(message), 0);

    // Client communication
    while (1) {
      memset(buffer, 0, 1024);
      recv(newClientSockfd, buffer, 1024, 0);

      // Broadcast message to other clients
      for (int i = 0; i < clients; i++) {
        if (clientSockfd[i] != newClientSockfd) {
          send(clientSockfd[i], buffer, strlen(buffer), 0);
        }
      }

      // Check for exit message
      if (strcmp(buffer, "exit") == 0) {
        break;
      }
    }

    // Close client connection
    close(newClientSockfd);
  }

  return 0;
}