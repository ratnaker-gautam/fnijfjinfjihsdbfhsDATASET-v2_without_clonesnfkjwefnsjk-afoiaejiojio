//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void handle_request(int sock);

int main(int argc, char *argv[]) {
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

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  listen(sock, 3);

  printf("Listening on port %d...\n", PORT);

  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("accept failed");
      exit(1);
    }

    handle_request(client_sock);

    close(client_sock);
  }

  return 0;
}

void handle_request(int sock) {
  char buffer[1024];
  int bytes_read = read(sock, buffer, 1024);
  if (bytes_read < 0) {
    perror("read failed");
    exit(1);
  }

  buffer[bytes_read] = 0; // null-terminate the string

  printf("Received request: %s\n", buffer);

  // Serve the HTML page
  char *html = "<html><body>Hello World!</body></html>";
  send(sock, html, strlen(html), 0);

  close(sock);
}