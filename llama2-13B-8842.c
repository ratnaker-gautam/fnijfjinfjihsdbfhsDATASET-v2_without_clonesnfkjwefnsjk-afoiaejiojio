//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sock1, sock2;
  struct sockaddr_in server, client;
  socklen_t clilen;
  char buffer[256];
  char message[256];

  // Create socket
  sock1 = socket(AF_INET, SOCK_STREAM, 0);
  if (sock1 < 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind socket to address and port
  if (bind(sock1, (struct sockaddr*) &server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock1, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening for incoming connections...\n");

  // Accept incoming connection
  sock2 = accept(sock1, (struct sockaddr*) &client, &clilen);
  if (sock2 < 0) {
    perror("accept failed");
    exit(EXIT_FAILURE);
  }

  printf("Connection accepted from %s\n", inet_ntoa(client.sin_addr));

  // Send and receive messages
  while (1) {
    printf("Client: ");
    fgets(buffer, 255, stdin);
    send(sock2, buffer, strlen(buffer), 0);

    recv(sock2, message, 255, 0);
    printf("Server: %s\n", message);
  }

  close(sock1);
  close(sock2);

  return 0;
}