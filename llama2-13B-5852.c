//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080  // configurable port number
#define MAX_CLIENTS 5  // configurable maximum number of clients
#define BUFFER_SIZE 1024  // configurable buffer size

int main(int argc, char *argv[]) {
  int server_fd, client_fd;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[BUFFER_SIZE];
  int num_clients = 0;

  // create the server socket
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // set address and port number for the server
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // bind the server socket to the address and port
  if (bind(server_fd, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // listen for incoming client connections
  if (listen(server_fd, MAX_CLIENTS) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // accept an incoming client connection
    if ((client_fd = accept(server_fd, (struct sockaddr *)&client, &client_len)) < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    // handle incoming client messages
    while (1) {
      int bytes_read = read(client_fd, buffer, BUFFER_SIZE);
      if (bytes_read < 0) {
        perror("read failed");
        break;
      }
      printf("Server received message from client: %s\n", buffer);

      // send a response message back to the client
      char *message = "Hello, client!";
      send(client_fd, message, strlen(message), 0);
    }

    // close the client socket
    close(client_fd);

    // increment the number of clients connected
    num_clients++;

    // print the number of clients connected
    printf(" num_clients = %d\n", num_clients);
  }

  // close the server socket
  close(server_fd);

  return 0;
}