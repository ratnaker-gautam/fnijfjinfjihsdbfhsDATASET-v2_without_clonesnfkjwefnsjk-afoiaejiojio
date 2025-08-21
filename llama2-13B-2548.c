//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock, client_sock;
  struct sockaddr_in server, client;
  socklen_t clnt_len = sizeof(client);
  char buffer[256];
  int sum = 0;

  // Create a server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the server socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    client_sock = accept(sock, (struct sockaddr *)&client, &clnt_len);
    if (client_sock < 0) {
      perror("accept failed");
      continue;
    }

    // Read data from the client
    read(client_sock, buffer, 256);
    printf("Received message: %s\n", buffer);

    // Perform arithmetic operations on the received message
    sum = (int)strtol(buffer, NULL, 10);
    sum += (int)strtol(argv[1], NULL, 10);

    // Send the result back to the client
    char result[256];
    sprintf(result, "%d", sum);
    write(client_sock, result, strlen(result));

    // Close the client socket
    close(client_sock);
  }

  return 0;
}