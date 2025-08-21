//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// The port we will be listening on
#define PORT 8080
// The maximum number of clients we will accept
#define MAX_CLIENTS 10

int main() {
  // Create a socket for listening
  int listening_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (listening_socket == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Bind the socket to the port
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(PORT);
  if (bind(listening_socket, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for incoming connections
  if (listen(listening_socket, MAX_CLIENTS) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Accept incoming connections
  while (1) {
    // Accept a connection
    int client_socket = accept(listening_socket, NULL, NULL);
    if (client_socket == -1) {
      perror("accept");
      continue;
    }

    // Read the message from the client
    char buffer[1024];
    int bytes_read = read(client_socket, buffer, sizeof(buffer));
    if (bytes_read == -1) {
      perror("read");
      close(client_socket);
      continue;
    }

    // Print the message from the client
    printf("Message from client: %s\n", buffer);

    // Send a message back to the client
    char *message = "Thank you for your message!\n";
    int bytes_written = write(client_socket, message, strlen(message));
    if (bytes_written == -1) {
      perror("write");
      close(client_socket);
      continue;
    }

    // Close the client socket
    close(client_socket);
  }

  // Close the listening socket
  close(listening_socket);

  return EXIT_SUCCESS;
}