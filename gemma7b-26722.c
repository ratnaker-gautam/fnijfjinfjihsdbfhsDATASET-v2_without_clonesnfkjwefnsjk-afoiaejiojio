//Gemma-7B DATASET v1.0 Category: Chat server ; Style: single-threaded
#include <stdio.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>

#define MAX_CLIENTS 5

int main() {
  int sockfd, clientfd[MAX_CLIENTS], new_client_fd, client_num = 0;
  char buf[1024];

  // Create a TCP socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(65535));
  if (sockfd < 0) {
    perror("Error creating socket");
    return 1;
  }

  // Bind the socket to a port
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error binding socket");
    return 1;
  }

  // Listen for clients
  while (1) {
    // Accept a client connection
    new_client_fd = accept(sockfd, NULL, NULL);
    if (new_client_fd < 0) {
      perror("Error accepting client connection");
      continue;
    }

    // Increment the client number
    client_num++;

    // Create a new socket for the client
    clientfd[client_num] = new_client_fd;

    // Send a welcome message to the client
    sprintf(buf, "Welcome to the chat server, client %d!", client_num);
    send(clientfd[client_num], buf, strlen(buf), 0);

    // Listen for messages from the client
    while (1) {
      // Receive a message from the client
      recv(clientfd[client_num], buf, 1024, 0);

      // Broadcast the message to the other clients
      for (int i = 0; i < client_num; i++) {
        if (clientfd[i] != clientfd[client_num]) {
          send(clientfd[i], buf, strlen(buf), 0);
        }
      }

      // Check if the client has disconnected
      if (strcmp(buf, "quit") == 0) {
        break;
      }
    }

    // Close the client socket
    close(clientfd[client_num]);

    // Decrement the client number
    client_num--;
  }

  // Close the server socket
  close(sockfd);

  return 0;
}