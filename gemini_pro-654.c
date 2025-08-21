//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
  // Hey, there! Let's create a server socket!
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) {
    perror("Socket creation failed! Curse this Socket API!");
    exit(1);
  }

  // We'll assign our server to a specific address and port!
  struct sockaddr_in server_address;
  bzero((char *) &server_address, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(8080); // This is our special port number!
  server_address.sin_addr.s_addr = INADDR_ANY;

  // Time to bind our server to its address and port!
  if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
    perror("Bind failed! Oh, the networking gods hate us!");
    exit(1);
  }

  // Let's tell the server to listen for incoming connections!
  if (listen(server_socket, 5) < 0) { // 5 is the maximum number of connections allowed in the queue
    perror("Listen failed! The server's ears must be clogged!");
    exit(1);
  }

  // Excellent! Now we'll wait for a client to connect!
  struct sockaddr_in client_address;
  socklen_t client_address_size = sizeof(client_address);
  int client_socket = accept(server_socket, (struct sockaddr *) &client_address, &client_address_size);
  if (client_socket < 0) {
    perror("Accept failed! No clients want to play with us!");
    exit(1);
  }

  // Time to communicate with the client!
  char buffer[256];
  while (1) {
    // Let's read what the client has to say!
    bzero(buffer, sizeof(buffer));
    int bytes_received = read(client_socket, buffer, sizeof(buffer));
    if (bytes_received < 0) {
      perror("Read failed! The client has gone mute!");
      break;
    }

    // We got something! Let's echo it back to the client!
    int bytes_sent = write(client_socket, buffer, bytes_received);
    if (bytes_sent < 0) {
      perror("Write failed! The client's ears must be blocked!");
      break;
    }
  }

  // We're done chatting! Time to clean up!
  close(client_socket);
  close(server_socket);

  return 0;
}