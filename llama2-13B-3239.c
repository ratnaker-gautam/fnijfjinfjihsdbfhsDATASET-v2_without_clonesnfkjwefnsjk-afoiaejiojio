//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BRAVE_SOCKET_PORT 8080
#define BRAVE_SOCKET_MAX_CLIENT_LENGTH 1024

int main(void) {
  int brave_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (brave_socket < 0) {
    perror("Error creating socket");
    return 1;
  }

  struct sockaddr_in brave_server_address = {
    .sin_family = AF_INET,
    .sin_port = htons(BRAVE_SOCKET_PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(brave_socket, (struct sockaddr *)&brave_server_address, sizeof(brave_server_address)) < 0) {
    perror("Error binding socket");
    return 1;
  }

  if (listen(brave_socket, 3) < 0) {
    perror("Error listening for connections");
    return 1;
  }

  printf("Brave socket listening on port %d...\n", BRAVE_SOCKET_PORT);

  while (1) {
    int brave_client_socket = accept(brave_socket, NULL, NULL);
    if (brave_client_socket < 0) {
      perror("Error accepting connection");
      continue;
    }

    char brave_client_message[BRAVE_SOCKET_MAX_CLIENT_LENGTH];
    read(brave_client_socket, brave_client_message, BRAVE_SOCKET_MAX_CLIENT_LENGTH);
    printf("Received message from client: %s\n", brave_client_message);

    char* brave_server_message = "Hello, brave client!";
    send(brave_client_socket, brave_server_message, strlen(brave_server_message), 0);

    close(brave_client_socket);
  }

  close(brave_socket);
  return 0;
}