//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 5555
#define MAX_CLIENTS 5

int main(int argc, char *argv[]) {
  int sock, client_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[256];
  int num_clients = 0;

  // Create the server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the server socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, MAX_CLIENTS) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (client_sock < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    // Print the client address and port
    printf("New client connection from %s on port %d...\n",
           inet_ntoa(client.sin_addr), ntohs(client.sin_port));

    // Handle the client connection
    while (1) {
      // Receive data from the client
      recv(client_sock, buffer, 256, 0);

      // Send a response back to the client
      send(client_sock, "Hello, client!", 13, 0);

      // Check if the client has closed the connection
      if (recv(client_sock, buffer, 1, 0) < 0) {
        break;
      }
    }

    // Close the client socket
    close(client_sock);

    // Increment the number of clients
    num_clients++;

    // Print the number of clients
    printf("Number of clients: %d\n", num_clients);
  }

  // Close the server socket
  close(sock);

  return 0;
}