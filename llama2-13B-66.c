//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main(void) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    return 1;
  }

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8080);

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    return 1;
  }

  if (listen(sock, 3) < 0) {
    perror("listen failed");
    return 1;
  }

  printf("Listening for connections on port 8080...\n");

  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("accept failed");
      continue;
    }

    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    read(client_sock, buffer, BUFFER_SIZE);
    printf("Client request: %s\n", buffer);

    char *request = strtok(buffer, "\n");
    if (request == NULL) {
      printf("Invalid request\n");
      close(client_sock);
      continue;
    }

    if (strcmp(request, "GET /") == 0) {
      printf("Server responding with HTTP/1.0 200 OK\n");
      char *html = "<html><body>Hello World!</body></html>";
      send(client_sock, html, strlen(html), 0);
    } else {
      printf("Invalid request\n");
      close(client_sock);
    }

    close(client_sock);
  }

  close(sock);
  return 0;
}