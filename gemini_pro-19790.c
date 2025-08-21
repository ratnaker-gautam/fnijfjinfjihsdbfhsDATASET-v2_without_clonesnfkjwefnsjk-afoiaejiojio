//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10

int main() {
  // Create a socket.
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Bind the socket to an address.
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(8080);
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for connections.
  if (listen(server_socket, MAX_CLIENTS) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Accept connections.
  int client_sockets[MAX_CLIENTS];
  for (int i = 0; i < MAX_CLIENTS; i++) {
    client_sockets[i] = -1;
  }

  while (1) {
    // Accept a connection.
    struct sockaddr_in client_address;
    socklen_t client_address_len = sizeof(client_address);
    int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len);
    if (client_socket == -1) {
      perror("accept");
      continue;
    }

    // Add the client socket to the list of client sockets.
    for (int i = 0; i < MAX_CLIENTS; i++) {
      if (client_sockets[i] == -1) {
        client_sockets[i] = client_socket;
        break;
      }
    }

    // Send a welcome message to the client.
    const char *welcome_message = "Welcome to the chat server!\n";
    if (send(client_socket, welcome_message, strlen(welcome_message), 0) == -1) {
      perror("send");
      continue;
    }

    // Receive messages from the client.
    while (1) {
      char buffer[256];
      memset(buffer, 0, sizeof(buffer));
      if (recv(client_socket, buffer, sizeof(buffer), 0) == -1) {
        perror("recv");
        break;
      }

      // Broadcast the message to all other clients.
      for (int i = 0; i < MAX_CLIENTS; i++) {
        if (client_sockets[i] != -1 && client_sockets[i] != client_socket) {
          if (send(client_sockets[i], buffer, strlen(buffer), 0) == -1) {
            perror("send");
            break;
          }
        }
      }
    }

    // Close the client socket.
    close(client_socket);
  }

  // Close the server socket.
  close(server_socket);

  return EXIT_SUCCESS;
}