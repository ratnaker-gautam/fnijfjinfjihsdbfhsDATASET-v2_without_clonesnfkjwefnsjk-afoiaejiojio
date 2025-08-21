//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
  int sock, port;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[1024];

  // Initialize socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(12345);

  // Bind socket to address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, PORT_RANGE) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  // Accept and connect to client
  printf("Waiting for client...\n");
  client_len = sizeof(client);
  if ((sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  // Send and receive data
  printf("Connected to client...\n");
  send(sock, "Hello, client!", 13, 0);
  recv(sock, buffer, 1024, 0);
  printf("Received message: %s\n", buffer);

  // Close socket and exit
  close(sock);
  printf("Connection closed\n");
  exit(EXIT_SUCCESS);
}