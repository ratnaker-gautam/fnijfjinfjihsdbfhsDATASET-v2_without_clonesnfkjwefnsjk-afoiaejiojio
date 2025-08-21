//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_HTTP_HEADER_SIZE 4096

void handle_connection(int socket) {
  char buffer[MAX_HTTP_HEADER_SIZE];
  int bytes_received = recv(socket, buffer, MAX_HTTP_HEADER_SIZE, 0);

  if (bytes_received <= 0) {
    close(socket);
    return;
  }

  char *request_line = strtok(buffer, "\r\n");
  char *method = strtok(request_line, " ");
  char *path = strtok(NULL, " ");
  char *http_version = strtok(NULL, "\r");

  printf("Received request: %s %s %s\n", method, path, http_version);

  char *response_header = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: 12\r\n\r\n";
  send(socket, response_header, strlen(response_header), 0);

  char *response_body = "Hello, world!";
  send(socket, response_body, strlen(response_body), 0);

  close(socket);
}

int main() {
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);

  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(8080);
  server_address.sin_addr.s_addr = INADDR_ANY;

  bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address));

  listen(server_socket, 5);

  while (1) {
    int client_socket = accept(server_socket, NULL, NULL);

    if (client_socket < 0) {
      perror("accept");
      continue;
    }

    handle_connection(client_socket);
  }

  close(server_socket);

  return 0;
}