//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  listen(sock, 3); // listen for 3 incoming connections

  int client_sock;
  socklen_t client_addr_len = sizeof(struct sockaddr_in);
  char buffer[256];

  while (1) {
    client_sock = accept(sock, (struct sockaddr *)&server_addr, &client_addr_len);
    if (client_sock < 0) {
      perror("Accept failed");
      exit(EXIT_FAILURE);
    }

    printf("Connection from %s\n", inet_ntoa(server_addr.sin_addr));

    bzero(buffer, 256);
    read(client_sock, buffer, 256);
    printf("Client message: %s\n", buffer);

    char *message = "Hello, World!";
    send(client_sock, message, strlen(message), 0);

    close(client_sock);
  }

  close(sock);
  return 0;
}