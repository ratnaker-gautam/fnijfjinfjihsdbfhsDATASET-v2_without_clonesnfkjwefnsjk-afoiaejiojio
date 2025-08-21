//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888

int main(int argc, char *argv[]) {
  int sock, conn_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[256];
  int recv_len = 0;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number
  server.sin_family = AF_INET;
  server.sin_port = htons(PORT);
  inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

  // Bind the socket
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening on port %d...\n", PORT);

  // Accept an incoming connection
  conn_sock = accept(sock, (struct sockaddr *)&client, &client_len);
  if (conn_sock < 0) {
    perror("accept failed");
    exit(EXIT_FAILURE);
  }

  printf("Connection established with client...\n");

  // Read from the client
  recv_len = recv(conn_sock, buffer, 256, 0);
  if (recv_len < 0) {
    perror("recv failed");
    exit(EXIT_FAILURE);
  }
  printf("Received message: %s\n", buffer);

  // Send a response back to the client
  char *message = "Hello, client! This is the server.";
  send(conn_sock, message, strlen(message), 0);

  // Close the connection
  close(conn_sock);

  return 0;
}