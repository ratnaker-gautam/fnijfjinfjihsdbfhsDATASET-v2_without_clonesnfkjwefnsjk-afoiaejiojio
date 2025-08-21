//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 10
#define MESSAGE_BUFFER_SIZE 1024

int main(void) {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(1);
  }

  // Set address and port number
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(8080),
    .sin_addr.s_addr = INADDR_ANY
  };

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, MAX_CLIENT_CONNECTIONS) < 0) {
    perror("listen failed");
    exit(1);
  }

  // Accept an incoming connection
  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("accept failed");
    exit(1);
  }

  // Greet the client
  char greet_message[] = "Hello, client! How may I assist you today?";
  send(client_sock, greet_message, strlen(greet_message), 0);

  // Receive the client's message
  char message[MESSAGE_BUFFER_SIZE];
  recv(client_sock, message, MESSAGE_BUFFER_SIZE, 0);

  // Print the client's message
  printf("Client says: %s\n", message);

  // Send a response to the client
  char response[] = "Thank you for your message!";
  send(client_sock, response, strlen(response), 0);

  // Close the socket
  close(client_sock);

  return 0;
}