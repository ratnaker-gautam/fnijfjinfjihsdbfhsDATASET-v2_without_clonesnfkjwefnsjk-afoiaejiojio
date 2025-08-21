//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: careful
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
    perror("socket creation failed");
    exit(1);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(80),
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

  printf("Listening on port %d...\n", server_addr.sin_port);

  char buffer[BUFFER_SIZE];
  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("accept failed");
      continue;
    }

    printf("Accepted connection from client...\n");

    // Serve the single HTML page
    char *html = "<!DOCTYPE html>\n<html>\n<head>\n<title>Simple Web Server</title>\n</head>\n<body>\n<h1>Hello World!</h1>\n</body>\n</html>";
    send(client_sock, html, strlen(html), 0);

    // Close the connection
    close(client_sock);
  }

  close(sock);

  return 0;
}