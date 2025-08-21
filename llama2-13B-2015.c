//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/wait.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock1, sock2;
  struct sockaddr_in server, client;
  socklen_t clen = sizeof(struct sockaddr_in);
  char buffer[256];
  int len;

  // Create the socket
  sock1 = socket(AF_INET, SOCK_STREAM, 0);
  if (sock1 < 0) {
    perror("socket creation failed");
    exit(1);
  }

  // Set up the server socket
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  if (bind(sock1, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(1);
  }

  if (listen(sock1, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  // Create the client socket
  sock2 = socket(AF_INET, SOCK_STREAM, 0);
  if (sock2 < 0) {
    perror("socket creation failed");
    exit(1);
  }

  // Connect the client to the server
  memset(&client, 0, sizeof(client));
  client.sin_family = AF_INET;
  client.sin_addr.s_addr = INADDR_ANY;
  client.sin_port = htons(PORT);

  if (connect(sock2, (struct sockaddr *)&client, sizeof(client)) < 0) {
    perror("connect failed");
    exit(1);
  }

  printf("Client connected to server...\n");

  while (1) {
    // Read from the client
    len = recv(sock2, buffer, 255, 0);
    if (len < 0) {
      perror("recv failed");
      exit(1);
    }

    // Send the message to the server
    send(sock1, buffer, len, 0);

    // Receive from the server
    len = recv(sock1, buffer, 255, 0);
    if (len < 0) {
      perror("recv failed");
      exit(1);
    }

    // Send the message to the client
    send(sock2, buffer, len, 0);
  }

  return 0;
}