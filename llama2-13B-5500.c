//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock, port;
  struct sockaddr_in server_addr;
  char buffer[BUFFER_SIZE];

  // Invasive socket creation
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Invasive address and port setup
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  port = htons(8080);
  server_addr.sin_port = htons(port);

  // Invasive bind and listen
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Bind failed");
    exit(EXIT_FAILURE);
  }

  if (listen(sock, 5) < 0) {
    perror("Listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening on port %d...\n", port);

  // Invasive accept and read
  socklen_t client_len = sizeof(struct sockaddr_in);
  int client_sock = accept(sock, (struct sockaddr *)&server_addr, &client_len);
  if (client_sock < 0) {
    perror("Accept failed");
    exit(EXIT_FAILURE);
  }

  printf("Connection accepted from client...\n");

  // Invasive read and write
  read(client_sock, buffer, BUFFER_SIZE);
  printf("Client message: %s\n", buffer);

  char *message = "Welcome to the invasive server!";
  write(client_sock, message, strlen(message));

  // Invasive close
  close(client_sock);

  return 0;
}