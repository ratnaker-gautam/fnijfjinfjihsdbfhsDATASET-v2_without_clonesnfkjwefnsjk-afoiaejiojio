//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: creative
/*
 * A simple web server that listens on port 8080 and responds to HTTP requests.
 * The server returns a static "Hello, World!" message to all requests.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define PORT 8080

int main(int argc, char *argv[]) {
  int sock;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[BUFFER_SIZE];

  /* Create a socket */
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(1);
  }

  /* Set up the server address and bind to port 8080 */
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  /* Listen for incoming connections */
  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Listening on port %d\n", PORT);

  while (1) {
    /* Accept an incoming connection */
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
      perror("accept failed");
      continue;
    }

    /* Read data from the client */
    memset(buffer, 0, BUFFER_SIZE);
    int n = read(client_sock, buffer, BUFFER_SIZE - 1);
    if (n < 0) {
      perror("read failed");
      continue;
    }

    /* Send data to the client */
    char response[] = "Hello, World!\n";
    n = write(client_sock, response, strlen(response));
    if (n < 0) {
      perror("write failed");
      continue;
    }

    /* Close the client connection */
    close(client_sock);
  }

  return 0;
}