//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// My awesome TCP server!
int main() {
  // I'm so excited to create my TCP server!
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("Socket creation failed!");
    exit(1);
  }

  // Now, let's give my server a snazzy address!
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(8080); // I'm ready to listen on port 8080!
  server_address.sin_addr.s_addr = INADDR_ANY; // Accepting connections from any IP address

  // Time to bind my server to its address!
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("Bind failed!");
    exit(1);
  }

  // I'm ready to listen for incoming connections!
  if (listen(server_socket, 5) == -1) { // I can handle up to 5 pending connections
    perror("Listen failed!");
    exit(1);
  }

  // Now, let's wait for a client to connect!
  int client_socket;
  struct sockaddr_in client_address;
  socklen_t client_address_length = sizeof(client_address);
  while (1) { // I'm always ready to serve!
    client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
    if (client_socket == -1) {
      perror("Accept failed!");
      continue; // Don't give up, keep trying!
    }

    // I've got a client! Let's make them feel welcome.
    char welcome_message[] = "Welcome to my awesome TCP server!\n";
    if (send(client_socket, welcome_message, strlen(welcome_message), 0) == -1) {
      perror("Send failed!");
      close(client_socket);
      continue; // Don't worry, we'll try again with the next client!
    }

    // Let's chat!
    char buffer[1024];
    while (1) {
      // Wait for the client to send something.
      int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
      if (bytes_received == -1) {
        perror("Recv failed!");
        close(client_socket);
        break; // Time to say goodbye!
      } else if (bytes_received == 0) {
        // The client has closed the connection.
        printf("Client closed the connection.\n");
        close(client_socket);
        break; // Farewell, my friend!
      }

      // Echo the client's message back to them.
      if (send(client_socket, buffer, bytes_received, 0) == -1) {
        perror("Send failed!");
        close(client_socket);
        break; // Oh no, something went wrong!
      }
    }
  }

  // Time to say goodbye to my server!
  close(server_socket);
  return 0;
}