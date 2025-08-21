//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
  int sock, client_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[BUFFER_SIZE];

  // Create the server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set address and port number
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the server socket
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

  // Accept an incoming connection
  client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
  if (client_sock < 0) {
    perror("Accept failed");
    exit(1);
  }

  printf("Connection accepted from client IP address %s and port %d...\n",
         inet_ntoa(client.sin_addr), ntohs(client.sin_port));

  // Read data from the client
  read(client_sock, buffer, BUFFER_SIZE);
  printf("Client message: %s\n", buffer);

  // Calculate the sum of the two numbers
  int num1 = atoi(buffer);
  int num2 = atoi(buffer);
  int sum = num1 + num2;

  // Send the sum back to the client
  char sum_str[20];
  sprintf(sum_str, "%d", sum);
  send(client_sock, sum_str, strlen(sum_str), 0);

  // Close the client socket
  close(client_sock);

  return 0;
}