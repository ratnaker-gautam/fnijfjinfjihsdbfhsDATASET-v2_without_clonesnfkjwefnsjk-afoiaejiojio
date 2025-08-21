//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main() {
  int sock, conn_sock;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[BUFFER_SIZE];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number of the server
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8888);

  // Bind the socket to the address and port
  bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

  // Listen for incoming connections
  listen(sock, 3);

  printf("Server listening on port %d...\n", server_addr.sin_port);

  // Accept an incoming connection
  conn_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
  if (conn_sock < 0) {
    perror("accept failed");
    exit(EXIT_FAILURE);
  }

  printf("Connection accepted from client %s:%d\n",
         inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

  // Read data from the client
  read(conn_sock, buffer, BUFFER_SIZE);
  printf("Received message from client: %s\n", buffer);

  // Write a response back to the client
  char *message = "Hello, client!";
  write(conn_sock, message, strlen(message));

  // Close the connection
  close(conn_sock);

  return 0;
}