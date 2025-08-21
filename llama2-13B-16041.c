//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 80

int main(void) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(1);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_addr.s_addr = INADDR_ANY,
    .sin_port = htons(PORT)
  };

  if (bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  listen(sock, 3);

  printf("Listening for incoming connections...\n");

  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("accept failed");
    exit(1);
  }

  char buffer[1024];
  int bytes_read = read(client_sock, buffer, 1024);
  if (bytes_read < 0) {
    perror("read failed");
    exit(1);
  }

  printf("Received request: %s\n", buffer);

  char* method = strtok(buffer, " ");
  if (strcmp(method, "GET") != 0) {
    printf("Invalid request method\n");
    exit(1);
  }

  char* path = strtok(NULL, " ");
  printf("Request path: %s\n", path);

  char response[] = "Hello, World!";
  send(client_sock, response, strlen(response), 0);

  close(client_sock);

  return 0;
}