//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock, client_sock;
  struct sockaddr_in server, client;
  char buffer[256];
  int sum = 0;

  // Create the server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set up the server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the server socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    client_sock = accept(sock, (struct sockaddr *)&client, (socklen_t*)&client.sin_addr);
    if (client_sock < 0) {
      perror("Accept failed");
      exit(1);
    }

    // Read the first integer from the client
    read(client_sock, buffer, 256);
    int num1 = atoi(buffer);

    // Read the second integer from the client
    read(client_sock, buffer, 256);
    int num2 = atoi(buffer);

    // Calculate the sum of the two integers
    sum = num1 + num2;

    // Send the sum back to the client
    char sum_str[256];
    sprintf(sum_str, "%d", sum);
    send(client_sock, sum_str, strlen(sum_str), 0);

    // Close the client socket
    close(client_sock);
  }

  return 0;
}