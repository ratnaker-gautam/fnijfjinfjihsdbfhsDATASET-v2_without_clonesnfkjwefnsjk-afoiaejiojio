//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>

// Yeah, I know, this is not very Knuthian, but it's the only way to make this program work on both Linux and Windows.
#ifdef _WIN32
#include <winsock2.h>
#endif

#define PORT 4242
#define BUFFER_SIZE 1024
#define MAX_CONNECTIONS 10

// This function sets the socket to non-blocking mode.
int set_nonblocking(int socket) {
  int flags;
#ifdef _WIN32
  flags = fcntl(socket, F_GETFL, 0);
#else
  flags = fcntl(socket, F_GETFL);
#endif
  if (flags < 0) {
    perror("fcntl");
    return -1;
  }
  flags |= O_NONBLOCK;
#ifdef _WIN32
  if (fcntl(socket, F_SETFL, flags) < 0) {
#else
  if (fcntl(socket, F_SETFL, flags) == -1) {
#endif
    perror("fcntl");
    return -1;
  }
  return 0;
}

int main() {
  // Create a socket.
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Set the socket to non-blocking mode.
  if (set_nonblocking(server_socket) == -1) {
    return EXIT_FAILURE;
  }

  // Bind the socket to an address.
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT);
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections.
  if (listen(server_socket, MAX_CONNECTIONS) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Create an array of client sockets.
  int client_sockets[MAX_CONNECTIONS];
  for (int i = 0; i < MAX_CONNECTIONS; i++) {
    client_sockets[i] = -1;
  }

  // Loop forever, accepting new connections and handling data from existing connections.
  while (1) {
    // Accept new connections.
    struct sockaddr_in client_address;
    socklen_t client_address_length = sizeof(client_address);
    int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
    if (client_socket != -1) {
      // Set the new client socket to non-blocking mode.
      if (set_nonblocking(client_socket) == -1) {
        return EXIT_FAILURE;
      }

      // Add the new client socket to the array of client sockets.
      for (int i = 0; i < MAX_CONNECTIONS; i++) {
        if (client_sockets[i] == -1) {
          client_sockets[i] = client_socket;
          break;
        }
      }
    }

    // Handle data from existing connections.
    for (int i = 0; i < MAX_CONNECTIONS; i++) {
      if (client_sockets[i] != -1) {
        char buffer[BUFFER_SIZE];
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(client_sockets[i], buffer, BUFFER_SIZE, 0);
        if (bytes_received > 0) {
          // Send the data back to the client.
          if (send(client_sockets[i], buffer, bytes_received, 0) == -1) {
            perror("send");
            return EXIT_FAILURE;
          }
        } else if (bytes_received == 0) {
          // The client has closed the connection.
          close(client_sockets[i]);
          client_sockets[i] = -1;
        } else if (bytes_received == -1) {
          // An error occurred.
          perror("recv");
          return EXIT_FAILURE;
        }
      }
    }
  }

  // Close the server socket.
  close(server_socket);

  return EXIT_SUCCESS;
}