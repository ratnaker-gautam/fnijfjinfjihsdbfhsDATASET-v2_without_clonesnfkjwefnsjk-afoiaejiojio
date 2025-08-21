//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    exit(1);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_addr.s_addr = INADDR_ANY,
    .sin_port = htons(PORT)
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  listen(sock, 3);

  printf("Chat server listening on port %d...\n", PORT);

  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("accept failed");
      continue;
    }

    char buffer[1024];
    int bytes_read = read(client_sock, buffer, 1024);
    if (bytes_read < 0) {
      perror("read failed");
      close(client_sock);
      continue;
    }

    printf("Received message: %s\n", buffer);

    char *message = "Hello, client!";
    send(client_sock, message, strlen(message), 0);

    close(client_sock);
  }

  close(sock);
  return 0;
}