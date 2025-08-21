//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: imaginative
// The Enchanted Proxy

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// The mystical portal that connects to the distant web
int create_server_socket() {
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("Error creating server socket");
    exit(EXIT_FAILURE);
  }
  return server_socket;
}

// Bind the portal to the ethereal realm
int bind_server_socket(int server_socket) {
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT);

  int bind_result = bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address));
  if (bind_result == -1) {
    perror("Error binding server socket");
    exit(EXIT_FAILURE);
  }
  return bind_result;
}

// Listen for whisperings from distant browsers
int listen_for_connections(int server_socket) {
  int listen_result = listen(server_socket, SOMAXCONN);
  if (listen_result == -1) {
    perror("Error listening for connections");
    exit(EXIT_FAILURE);
  }
  return listen_result;
}

// Welcome weary travelers and serve their requests
void handle_connection(int client_socket) {
  char buffer[1024];
  int request_length = recv(client_socket, buffer, 1024, 0);
  if (request_length == -1) {
    perror("Error receiving request");
    exit(EXIT_FAILURE);
  }

  // Parse the arcane incantations
  char *request_line = strtok(buffer, "\r\n");
  char *method = strtok(request_line, " ");
  char *path = strtok(NULL, " ");
  char *protocol = strtok(NULL, " ");

  // Embark on a celestial journey to the distant web
  int remote_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (remote_socket == -1) {
    perror("Error creating remote socket");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in remote_address;
  memset(&remote_address, 0, sizeof(remote_address));
  remote_address.sin_family = AF_INET;
  remote_address.sin_addr.s_addr = inet_addr("8.8.8.8");
  remote_address.sin_port = htons(80);

  int connect_result = connect(remote_socket, (struct sockaddr *)&remote_address, sizeof(remote_address));
  if (connect_result == -1) {
    perror("Error connecting to remote server");
    exit(EXIT_FAILURE);
  }

  // Relay whispers between realms
  char remote_buffer[1024];
  int sent_bytes = send(remote_socket, buffer, request_length, 0);
  if (sent_bytes == -1) {
    perror("Error sending request to remote server");
    exit(EXIT_FAILURE);
  }

  int received_bytes = recv(remote_socket, remote_buffer, 1024, 0);
  if (received_bytes == -1) {
    perror("Error receiving response from remote server");
    exit(EXIT_FAILURE);
  }

  // Echo celestial whispers back to the weary traveler
  int forwarded_bytes = send(client_socket, remote_buffer, received_bytes, 0);
  if (forwarded_bytes == -1) {
    perror("Error forwarding response to client");
    exit(EXIT_FAILURE);
  }

  close(remote_socket);
}

// The main incantation
int main() {
  int server_socket = create_server_socket();
  int bind_result = bind_server_socket(server_socket);
  int listen_result = listen_for_connections(server_socket);

  while (1) {
    struct sockaddr_in client_address;
    socklen_t client_address_length = sizeof(client_address);
    int client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
    if (client_socket == -1) {
      perror("Error accepting connection");
      exit(EXIT_FAILURE);
    }

    handle_connection(client_socket);
    close(client_socket);
  }

  close(server_socket);
  return 0;
}