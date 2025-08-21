//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(8080),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  listen(sock, 3);

  while (1) {
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
      perror("Accept failed");
      continue;
    }

    char buffer[BUFFER_SIZE];
    int bytes_read = read(client_sock, buffer, BUFFER_SIZE);
    if (bytes_read < 0) {
      perror("Read failed");
      close(client_sock);
      continue;
    }

    // Check if the client packet matches the specified criteria
    if (strcmp(buffer, "HELLO") != 0) {
      close(client_sock);
      printf("Dropped packet: %s\n", buffer);
      continue;
    }

    // If the packet matches, send a response back to the client
    char *response = "Hello, client!";
    send(client_sock, response, strlen(response), 0);

    close(client_sock);
  }

  close(sock);
  return 0;
}