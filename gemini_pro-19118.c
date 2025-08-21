//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10

int main() {
  // Get ready for some TCP/IP shenanigans!
  int server_socket, client_socket;
  struct sockaddr_in server_address, client_address;
  int addrlen = sizeof(client_address);
  char buffer[1024];

  // Create the server socket. This is like opening a door for clients to connect to.
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("Socket creation failed");
    return 1;
  }

  // Set up the server address. This is like putting a sign on the door with the address of the server.
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT);

  // Bind the server socket to the server address. This is like sticking the sign on the door.
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("Bind failed");
    return 1;
  }

  // Listen for clients. This is like putting out a "Welcome" mat.
  if (listen(server_socket, MAX_CLIENTS) == -1) {
    perror("Listen failed");
    return 1;
  }

  // Now, let's wait for a client to connect.
  printf("Waiting for a client to connect...\n");
  client_socket = accept(server_socket, (struct sockaddr *)&client_address, &addrlen);
  if (client_socket == -1) {
    perror("Accept failed");
    return 1;
  }

  // Yay! A client connected. Let's chat!
  printf("Client connected. Let's get this party started!\n");

  // Receive messages from the client.
  while (1) {
    memset(buffer, 0, sizeof(buffer));
    if (recv(client_socket, buffer, sizeof(buffer), 0) == -1) {
      perror("Receive failed");
      return 1;
    }

    // Print the message from the client.
    printf("Client: %s\n", buffer);

    // Send a message back to the client.
    snprintf(buffer, sizeof(buffer), "Server: I heard you loud and clear, my friend!");
    if (send(client_socket, buffer, strlen(buffer), 0) == -1) {
      perror("Send failed");
      return 1;
    }
  }

  // Close the client socket. This is like saying goodbye and closing the door behind them.
  close(client_socket);

  // Close the server socket. This is like locking the door after everyone has left.
  close(server_socket);

  return 0;
}