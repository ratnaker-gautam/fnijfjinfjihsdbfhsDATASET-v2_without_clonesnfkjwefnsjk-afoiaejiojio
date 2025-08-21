//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10

int main() {
  int server_fd, new_socket, valread;
  struct sockaddr_in address;
  int addrlen = sizeof(address);
  int opt = 1;
  int clients[MAX_CLIENTS];
  int max_clients = 0;
  char buffer[1024] = {0};

  // Creating socket file descriptor
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Setting socket options to allow multiple connections
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("setsockopt");
    exit(EXIT_FAILURE);
  }

  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);

  // Binding socket to address
  if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listening for incoming connections
  if (listen(server_fd, MAX_CLIENTS) < 0) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  // Loop to handle multiple clients
  while (1) {
    // Accepting new connection
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
      perror("accept");
      exit(EXIT_FAILURE);
    }

    // Adding new client to clients array
    for (int i = 0; i < MAX_CLIENTS; i++) {
      if (clients[i] == 0) {
        clients[i] = new_socket;
        if (i > max_clients) {
          max_clients = i;
        }
        break;
      }
    }

    // Sending welcome message to new client
    char *welcome_message = "Welcome to the chat server!\n";
    send(new_socket, welcome_message, strlen(welcome_message), 0);

    // Loop to handle client communication
    while (1) {
      // Reading message from client
      valread = read(new_socket, buffer, 1024);
      if (valread == 0) {
        // Client disconnected
        close(new_socket);
        for (int i = 0; i < MAX_CLIENTS; i++) {
          if (clients[i] == new_socket) {
            clients[i] = 0;
            break;
          }
        }
        break;
      }

      // Broadcasting message to all other clients
      for (int i = 0; i < MAX_CLIENTS; i++) {
        if (clients[i] != 0 && clients[i] != new_socket) {
          send(clients[i], buffer, valread, 0);
        }
      }
    }
  }

  // Closing the server socket
  close(server_fd);

  return 0;
}