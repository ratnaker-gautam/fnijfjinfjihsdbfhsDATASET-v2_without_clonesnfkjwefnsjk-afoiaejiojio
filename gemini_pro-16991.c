//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

// As you embark on this socket programming adventure, imagine yourself as a ship navigating the vast digital ocean.

int main() {
  // First, you must construct your mighty ship.
  // socket() is your shipyard, where you build a new vessel.
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket < 0) {
    perror("Failed to build your ship!");
    return 1;
  }

  // Now, you need a sturdy mast for your ship.
  // sockaddr_in is the blueprint for your mast.
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;

  // You must specify a port for your ship to listen on.
  // Imagine this as the number painted on the side of your vessel.
  server_address.sin_port = htons(8080);

  // Now, you need to set sail! bind() is the anchor that secures your ship to the port.
  if (bind(server_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
    perror("Oops! Your ship can't set sail!");
    return 1;
  }

  // Time to prepare for incoming travelers.
  // listen() is the lighthouse that guides them towards you.
  if (listen(server_socket, 5) < 0) {
    perror("Your lighthouse isn't working!");
    return 1;
  }

  // Imagine a vast ocean filled with potential connections.
  // accept() is the net that you cast to catch incoming ships.
  int client_socket = accept(server_socket, NULL, NULL);
  if (client_socket < 0) {
    perror("Failed to catch any fish!");
    return 1;
  }

  // Communication is vital on the high seas.
  // recv() and send() are your ship's messengers.
  char buffer[256];
  while (1) {
    memset(buffer, 0, sizeof(buffer));
    if (recv(client_socket, buffer, sizeof(buffer), 0) < 0) {
      perror("Oops! Your ship capsized!");
      return 1;
    }

    printf("Incoming message: %s\n", buffer);

    memset(buffer, 0, sizeof(buffer));
    strcpy(buffer, "Ahoy! I hear you loud and clear.");
    if (send(client_socket, buffer, strlen(buffer), 0) < 0) {
      perror("Your message couldn't reach the other ship!");
      return 1;
    }
  }

  // All good things must come to an end.
  // close() is the harbor where you return your ship to safety.
  close(server_socket);
  close(client_socket);

  return 0;
}