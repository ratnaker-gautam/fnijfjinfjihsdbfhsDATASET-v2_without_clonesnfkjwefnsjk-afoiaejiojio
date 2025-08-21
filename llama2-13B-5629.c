//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock, client_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[BUFFER_SIZE];

  // Create the server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set up the server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the server socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
      perror("Accept failed");
      continue;
    }

    // Spell check the client's message
    printf("Client message: %s\n", buffer);
    spell_check(buffer);

    // Send the corrected message back to the client
    send(client_sock, buffer, strlen(buffer), 0);

    // Close the client socket
    close(client_sock);
  }

  return 0;
}

void spell_check(char *message) {
  int sock, client_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[BUFFER_SIZE];

  // Create the client socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set up the client address
  memset(&client, 0, sizeof(client));
  client.sin_family = AF_INET;
  client.sin_addr.s_addr = INADDR_ANY;
  client.sin_port = htons(PORT);

  // Connect the client socket to the server
  if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Connect failed");
    exit(1);
  }

  // Send the message to the server for spell checking
  send(sock, message, strlen(message), 0);

  // Receive the corrected message from the server
  recv(sock, buffer, BUFFER_SIZE, 0);

  // Print the corrected message
  printf("Corrected message: %s\n", buffer);

  // Close the client socket
  close(sock);
}