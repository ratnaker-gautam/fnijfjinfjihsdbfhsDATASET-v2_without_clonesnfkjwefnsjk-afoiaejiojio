//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/select.h>

#define PORT_RANGE 1024
#define MAX_CLIENTS 5

int main(int argc, char *argv[]) {
  int sock = 0;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  int client_count = 0;
  char buffer[1024];

  // Create the server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port for the server
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(1234);

  // Bind the server socket
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, MAX_CLIENTS) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening for incoming connections...\n");

  // Accept incoming connections
  while (1) {
    // Wait for an incoming connection
    client_len = sizeof(client_addr);
    if (accept(sock, (struct sockaddr *)&client_addr, &client_len) < 0) {
      perror("accept failed");
      continue;
    }

    // Print the IP address and port of the client
    printf("Connection accepted from %s port %d\n",
           inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Handle the client connection
    handle_client(sock, client_addr);

    // Close the client socket
    close(sock);
  }

  return 0;
}

void handle_client(int sock, struct sockaddr_in client_addr) {
  char client_message[1024];
  int client_len = recv(sock, client_message, 1024, 0);

  // Print the message from the client
  printf("Received message from client: %s\n", client_message);

  // Send a response back to the client
  char server_message[] = "Hello, client!";
  send(sock, server_message, strlen(server_message), 0);

  // Close the client socket
  close(sock);
}