//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_SERVER_LEN 1024

int main(void) {
  int sock_client, sock_server;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[256];

  // Create a socket
  sock_client = socket(AF_INET, SOCK_STREAM, 0);
  if (sock_client < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

  // Connect to the server
  if (connect(sock_client, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Connection failed");
    exit(EXIT_FAILURE);
  }

  // Print the client's address and port
  printf("Client address: %s\n", inet_ntoa(server_addr.sin_addr));
  printf("Client port: %d\n", ntohs(server_addr.sin_port));

  // Receive data from the server
  read(sock_client, buffer, 255);
  printf("Server message: %s\n", buffer);

  // Send a message back to the server
  strcpy(buffer, "Hello, server!");
  send(sock_client, buffer, strlen(buffer), 0);

  // Close the socket
  close(sock_client);

  return 0;
}