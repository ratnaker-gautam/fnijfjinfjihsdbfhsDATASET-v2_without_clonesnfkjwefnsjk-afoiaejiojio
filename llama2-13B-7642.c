//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888

int main(void) {
  int sock;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[256];

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set up server address
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  // Accept an incoming connection
  client_len = sizeof(client_addr);
  sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
  if (sock < 0) {
    perror("Accept failed");
    exit(1);
  }

  printf("Connection accepted from client IP address %s and port %d...\n",
         inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

  // Send and receive data
  while (1) {
    // Send data from server to client
    send(sock, "Hello, client!", 13, 0);

    // Receive data from client to server
    recv(sock, buffer, 256, 0);

    // Print received data
    printf("Received message from client: %s\n", buffer);

    // Close the socket
    close(sock);
    break;
  }

  return 0;
}