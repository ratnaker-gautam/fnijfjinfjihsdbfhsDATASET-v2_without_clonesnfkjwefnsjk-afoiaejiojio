//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_addr.s_addr = INADDR_ANY,
    .sin_port = htons(PORT)
  };

  // Set up the server address
  printf("Server listening on port %d...\n", PORT);
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind() failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen() failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening...\n");

  // Accept and handle incoming connections
  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    char buffer[1024];

    // Read message from client
    read(client_sock, buffer, 1024);
    printf("Client message: %s\n", buffer);

    // Send response back to client
    char* message = "Hello, client!";
    send(client_sock, message, strlen(message), 0);

    // Close connection
    close(client_sock);
  }

  return 0;
}