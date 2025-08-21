//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: active
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 50
#define MAX_PACKET_LEN 1024

int main() {
  int server_fd, client_fd;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[MAX_PACKET_LEN];
  int is_valid_client = 0;

  // Create the server socket
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set address and port number for the server
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(8080);

  // Bind the server socket to the address and port
  if (bind(server_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(server_fd, 3) < 0) {
    perror("Listening failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", server.sin_port);

  while (1) {
    // Accept an incoming connection
    if ((client_fd = accept(server_fd, (struct sockaddr *)&client, &client_len)) < 0) {
      perror("Accept failed");
      continue;
    }

    // Check if the client is a valid IP address
    if (!is_valid_ip(client.sin_addr.s_addr)) {
      close(client_fd);
      continue;
    }

    // Read data from the client
    read(client_fd, buffer, MAX_PACKET_LEN);

    // Check if the client is trying to connect to a forbidden port
    if (strstr(buffer, "CONNECT ") != NULL) {
      // Forbid the connection
      close(client_fd);
      printf("Connection refused: %s\n", buffer);
      continue;
    }

    // Allow the connection and print a welcome message
    printf("Welcome, %s! You have connected to my server.\n", buffer);

    // Send a response back to the client
    char *message = "Hello, client! This is my server.";
    send(client_fd, message, strlen(message), 0);

    // Close the client socket
    close(client_fd);
  }

  return 0;
}

// Function to check if an IP address is valid
int is_valid_ip(in_addr_t ip) {
  // Check if the IP address is a valid 32-bit address
  if (ip > 0x00000000 && ip < 0xFFFFFFFF) {
    return 1;
  }

  // Check if the IP address is a valid 16-bit address
  if (ip > 0x0000 && ip < 0xFFFF) {
    return 1;
  }

  return 0;
}