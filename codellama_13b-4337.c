//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: creative
// A creative C TCP/IP Programming example program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

int main(int argc, char *argv[]) {
  int sock, client_sock;
  struct sockaddr_in server, client;
  socklen_t client_len;
  char buffer[1024];
  char msg[] = "Hello, World!";

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(1);
  }

  // Initialize server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(3000);

  // Bind server address to socket
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  // Accept incoming connections
  client_len = sizeof(client);
  client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
  if (client_sock < 0) {
    perror("accept failed");
    exit(1);
  }

  // Send message to client
  send(client_sock, msg, strlen(msg), 0);

  // Receive message from client
  recv(client_sock, buffer, 1024, 0);

  // Print received message
  printf("Received: %s\n", buffer);

  // Close client socket
  close(client_sock);

  // Close server socket
  close(sock);

  return 0;
}