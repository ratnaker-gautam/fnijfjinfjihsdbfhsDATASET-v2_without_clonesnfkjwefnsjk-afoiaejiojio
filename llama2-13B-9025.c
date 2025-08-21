//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

void print_ports(int sock) {
  struct sockaddr_in server;
  socklen_t server_len = sizeof(server);
  char buffer[256];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(0);

  // Bind socket to address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind() failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, PORT_RANGE) < 0) {
    perror("listen() failed");
    exit(EXIT_FAILURE);
  }

  // Accept incoming connections
  while (1) {
    // Accept connection
    int client_sock = accept(sock, (struct sockaddr *)&server, &server_len);
    if (client_sock < 0) {
      perror("accept() failed");
      exit(EXIT_FAILURE);
    }

    // Print ports
    printf("Client connected from IP address %s and port %d\n",
           inet_ntoa(server.sin_addr), ntohs(server.sin_port));

    // Close client socket
    close(client_sock);
  }

  // Close server socket
  close(sock);
}

int main() {
  print_ports(0);
  return 0;
}