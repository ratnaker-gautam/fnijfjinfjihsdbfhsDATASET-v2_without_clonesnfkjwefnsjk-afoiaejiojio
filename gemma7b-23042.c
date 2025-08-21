//Gemma-7B DATASET v1.0 Category: Chat server ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#define MAX_CLIENTS 10

typedef struct Client {
  char name[256];
  int sockfd;
} Client;

Client clients[MAX_CLIENTS];

void handleClient(int sockfd) {
  int clientIndex = -1;
  for (int i = 0; i < MAX_CLIENTS; i++) {
    if (clients[i].sockfd == sockfd) {
      clientIndex = i;
      break;
    }
  }

  if (clientIndex == -1) {
    return;
  }

  char message[256];
  memset(message, 0, 256);

  // Receive message from client
  recv(sockfd, message, 256, 0);

  // Print message to all clients
  for (int i = 0; i < MAX_CLIENTS; i++) {
    if (clients[i].sockfd != sockfd) {
      send(clients[i].sockfd, message, strlen(message) + 1, 0);
    }
  }

  // Send message back to client
  send(sockfd, message, strlen(message) + 1, 0);

  // Close client connection
  close(sockfd);
  clients[clientIndex].sockfd = -1;
}

int main() {
  int listenfd, sockfd, clientfd;
  struct sockaddr_in serverSockaddr, clientSockaddr;

  // Create a socket
  listenfd = socket(AF_INET, SOCK_STREAM, htons(65535));

  // Bind the socket to a port
  serverSockaddr.sin_port = htons(8888);
  bind(listenfd, (struct sockaddr *)&serverSockaddr, sizeof(serverSockaddr));

  // Listen for clients
  while (1) {
    // Accept a client connection
    clientfd = accept(listenfd, (struct sockaddr *)&clientSockaddr, NULL);

    // Create a new client structure
    Client newClient;
    memset(&newClient, 0, sizeof(Client));
    newClient.sockfd = clientfd;

    // Add the new client to the list of clients
    for (int i = 0; i < MAX_CLIENTS; i++) {
      if (clients[i].sockfd == -1) {
        clients[i] = newClient;
        break;
      }
    }

    // Handle the client
    handleClient(clientfd);
  }

  return 0;
}