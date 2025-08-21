//LLAMA2-13B DATASET v1.0 Category: Simple Web Server ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_addr.s_addr = INADDR_ANY,
    .sin_port = htons(PORT)
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Listening on port %d...\n", PORT);

  while (1) {
    int client_sock = accept(sock, NULL, NULL);
    char buffer[1024];

    printf("Client connected...\n");

    while (read(client_sock, buffer, 1024) > 0) {
      printf("Received request: %s\n", buffer);

      if (strcmp(buffer, "/") == 0) {
        printf("Welcome to my simple web server!</br><a href=\"/index.html\">Go to index page</a>\n");
      } else if (strcmp(buffer, "/index.html") == 0) {
        printf("<html><body>Hello World!</body></html>\n");
      } else {
        printf("Invalid request\n");
      }
    }

    close(client_sock);
  }

  close(sock);

  return 0;
}