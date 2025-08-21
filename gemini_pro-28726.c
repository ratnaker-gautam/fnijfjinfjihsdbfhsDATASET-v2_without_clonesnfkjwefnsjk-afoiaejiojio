//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// The server function
void* server(void* args) {
  int server_fd, new_socket, valread;
  struct sockaddr_in address;
  int addrlen = sizeof(address);
  char buffer[1024] = {0};
  char* message = "Hello from server";

  // Creating a socket
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("In socket");
    exit(EXIT_FAILURE);
  }

  // Binding the socket to an address
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(8080);
  if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
    perror("In bind");
    exit(EXIT_FAILURE);
  }

  // Listening on the socket
  if (listen(server_fd, 3) < 0) {
    perror("In listen");
    exit(EXIT_FAILURE);
  }

  // Accepting a new connection
  if ((new_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen)) < 0) {
    perror("In accept");
    exit(EXIT_FAILURE);
  }

  // Reading a message from the client
  valread = read(new_socket, buffer, 1024);
  printf("%s\n", buffer);

  // Sending a message to the client
  send(new_socket, message, strlen(message), 0);

  // Closing the new socket
  close(new_socket);

  // Closing the server socket
  close(server_fd);

  return NULL;
}

// The client function
void* client(void* args) {
  int client_fd;
  struct sockaddr_in address;
  char buffer[1024] = {0};
  char* message = "Hello from client";

  // Creating a socket
  if ((client_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("In socket");
    exit(EXIT_FAILURE);
  }

  // Setting the address of the server
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = inet_addr("127.0.0.1");
  address.sin_port = htons(8080);

  // Connecting to the server
  if (connect(client_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
    perror("In connect");
    exit(EXIT_FAILURE);
  }

  // Sending a message to the server
  send(client_fd, message, strlen(message), 0);

  // Reading a message from the server
  read(client_fd, buffer, 1024);
  printf("%s\n", buffer);

  // Closing the client socket
  close(client_fd);

  return NULL;
}

int main() {
  pthread_t server_thread, client_thread;

  // Creating the server thread
  if (pthread_create(&server_thread, NULL, server, NULL) != 0) {
    perror("In pthread_create");
    exit(EXIT_FAILURE);
  }

  // Creating the client thread
  if (pthread_create(&client_thread, NULL, client, NULL) != 0) {
    perror("In pthread_create");
    exit(EXIT_FAILURE);
  }

  // Joining the server thread
  if (pthread_join(server_thread, NULL) != 0) {
    perror("In pthread_join");
    exit(EXIT_FAILURE);
  }

  // Joining the client thread
  if (pthread_join(client_thread, NULL) != 0) {
    perror("In pthread_join");
    exit(EXIT_FAILURE);
  }

  return 0;
}