//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: authentic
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
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("accept failed");
      continue;
    }

    char buffer[1024];
    read(client_sock, buffer, 1024);
    printf("Received request: %s\n", buffer);

    char *method = strtok(buffer, " ");
    char *path = strtok(NULL, " ");
    char *query = strtok(NULL, " ");

    if (strcmp(method, "GET") == 0) {
      if (strcmp(path, "/") == 0) {
        printf("Hello, World!");
      } else {
        printf("Invalid request: %s\n", path);
      }
    } else {
      printf("Invalid request method: %s\n", method);
    }

    close(client_sock);
  }

  close(sock);
  return 0;
}