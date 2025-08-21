//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    char buffer[1024];

    if (read(client_sock, buffer, 1024) < 0) {
      perror("read failed");
      exit(1);
    }

    printf("Client message: %s\n", buffer);

    if (strcmp(buffer, "SHUTDOWN") == 0) {
      printf("Shutting down server...\n");
      close(client_sock);
      break;
    }

    if (write(client_sock, "Hello, client!", 13) < 0) {
      perror("write failed");
      exit(1);
    }

    close(client_sock);
  }

  close(sock);
  return 0;
}