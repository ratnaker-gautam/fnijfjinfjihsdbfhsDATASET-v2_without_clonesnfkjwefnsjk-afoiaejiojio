//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(8080),
    .sin_addr.s_addr = inet_addr("127.0.0.1")
  };

  // Optimization 1: Use a single socket call to bind and listen
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening for connections...\n");

  // Optimization 2: Use a packed structure to store the message
  struct message {
    char data[BUFFER_SIZE];
  };

  struct message client_message;
  char server_message[BUFFER_SIZE];

  // Read the client message
  read(sock, &client_message, sizeof(client_message));

  // Optimization 3: Use a single read call to read the entire message
  printf("Client message: %s\n", client_message.data);

  // Send the server message
  strcpy(server_message, "Hello, client!");
  send(sock, server_message, strlen(server_message), 0);

  // Optimization 4: Use a single send call to send the entire message
  printf("Server message: %s\n", server_message);

  close(sock);

  return 0;
}