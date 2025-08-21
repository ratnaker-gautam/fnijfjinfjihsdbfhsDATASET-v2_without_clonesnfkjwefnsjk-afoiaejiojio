//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define maximum number of connected clients
#define MAX_CLIENTS 10

// Define port number
#define PORT 12345

// Define buffer size
#define BUF_SIZE 1024

// Define a structure to hold client data
typedef struct client {
  int sockfd;
  struct sockaddr_in addr;
  char username[BUF_SIZE];
} client_t;

// Define a list of connected clients
client_t clients[MAX_CLIENTS];

// Main server loop
int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Bind the socket to an address
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(PORT);
  addr.sin_addr.s_addr = htonl(INADDR_ANY);
  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for connections
  if (listen(sockfd, MAX_CLIENTS) == -1) {
    perror("listen");
    exit(1);
  }

  // Main loop
  while (1) {
    // Accept a new connection
    int newsockfd = accept(sockfd, (struct sockaddr *)&addr, (socklen_t *)&addr);
    if (newsockfd == -1) {
      perror("accept");
      continue;
    }

    // Find an empty slot in the clients list
    int i;
    for (i = 0; i < MAX_CLIENTS; i++) {
      if (clients[i].sockfd == 0) {
        break;
      }
    }

    // If there is no empty slot, reject the connection
    if (i == MAX_CLIENTS) {
      printf("Server is full!\n");
      close(newsockfd);
      continue;
    }

    // Add the new client to the list
    clients[i].sockfd = newsockfd;
    clients[i].addr = addr;
    strcpy(clients[i].username, "Anonymous");

    // Send a welcome message to the new client
    char welcome_msg[BUF_SIZE];
    sprintf(welcome_msg, "Welcome to the chat server! Your username is: %s\n", clients[i].username);
    if (send(newsockfd, welcome_msg, strlen(welcome_msg), 0) == -1) {
      perror("send");
      close(newsockfd);
      continue;
    }

    // Receive and broadcast messages from the new client
    char buf[BUF_SIZE];
    while (1) {
      // Receive a message from the client
      int bytes_received = recv(newsockfd, buf, BUF_SIZE, 0);
      if (bytes_received == -1) {
        perror("recv");
        close(newsockfd);
        break;
      }

      // If the client has disconnected, remove it from the list
      if (bytes_received == 0) {
        printf("Client has disconnected: %s\n", clients[i].username);
        close(newsockfd);
        clients[i].sockfd = 0;
        break;
      }

      // Otherwise, broadcast the message to all other clients
      char broadcast_msg[BUF_SIZE];
      sprintf(broadcast_msg, "[%s]: %s", clients[i].username, buf);
      for (int j = 0; j < MAX_CLIENTS; j++) {
        if (clients[j].sockfd != 0 && clients[j].sockfd != newsockfd) {
          if (send(clients[j].sockfd, broadcast_msg, strlen(broadcast_msg), 0) == -1) {
            perror("send");
          }
        }
      }
    }
  }

  // Close the socket
  close(sockfd);

  return 0;
}