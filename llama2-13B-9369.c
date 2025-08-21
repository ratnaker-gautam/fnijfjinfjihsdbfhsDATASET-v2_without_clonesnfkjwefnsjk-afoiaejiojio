//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock, client_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[256];

  // Create the server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set address and port number
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (client_sock < 0) {
      perror("Accept failed");
      continue;
    }

    // Receive data from the client
    recv(client_sock, buffer, 256, 0);
    printf("Received message from client: %s\n", buffer);

    // Check if the client's IP address is in the whitelist
    if (!is_ip_whitelisted(client.sin_addr.s_addr)) {
      // If not, block the connection
      close(client_sock);
      printf("Blocking incoming connection from %s\n", inet_ntoa(client.sin_addr));
      continue;
    }

    // Send a response back to the client
    send(client_sock, "Hello, client!", 13, 0);

    // Close the connection
    close(client_sock);
  }

  return 0;
}

// Function to check if an IP address is in the whitelist
int is_ip_whitelisted(in_addr_t ip) {
  // Initialize the whitelist array
  char *whitelist[] = {"192.168.1.1", "192.168.1.2", "192.168.1.3"};
  int whitelist_len = sizeof(whitelist) / sizeof(whitelist[0]);

  // Check if the IP address is in the whitelist
  for (int i = 0; i < whitelist_len; i++) {
    if (ip == inet_addr(whitelist[i])) {
      return 1;
    }
  }

  return 0;
}