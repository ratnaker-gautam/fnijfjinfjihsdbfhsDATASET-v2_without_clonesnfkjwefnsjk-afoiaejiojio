//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  // Surprise! I'm a talking server! 😱
  printf("Hello, client! 🤯 I'm a talking server! 😱\n");

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("binding failed");
    exit(1);
  }

  if (listen(sock, 3) < 0) {
    perror("listening failed");
    exit(1);
  }

  printf("Listening for incoming connections... 👀\n");

  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("accept failed");
    exit(1);
  }

  char buffer[1024];
  printf("Connection established! 🔥\n");

  while (1) {
    recv(client_sock, buffer, 1024, 0);
    printf("Client said: %s\n", buffer);

    // Surprise! I'm a talking client too! 😱
    char *message = "Hello, server! 🤔";
    send(client_sock, message, strlen(message), 0);

    printf("Server said: %s\n", message);
  }

  close(client_sock);
  close(sock);

  return 0;
}