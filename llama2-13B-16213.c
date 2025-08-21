//LLAMA2-13B DATASET v1.0 Category: Image Classification system ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock, cli_sock;
  struct sockaddr_in server, cli_server;
  socklen_t client_len = sizeof(cli_server);
  char buffer[1024];
  int image_len;

  // Create the server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(1);
  }

  // Set up the server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the server socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    cli_sock = accept(sock, (struct sockaddr *)&cli_server, &client_len);
    if (cli_sock < 0) {
      perror("accept failed");
      exit(1);
    }

    // Read the image from the client
    image_len = read(cli_sock, buffer, 1024);
    if (image_len < 0) {
      perror("read failed");
      exit(1);
    }

    // Send the image to the CNN server
    send(cli_sock, buffer, image_len, 0);

    // Receive the classification result from the CNN server
    recv(cli_sock, buffer, 1024, 0);

    // Print the classification result
    printf("Image classified as: %s\n", buffer);

    // Close the client socket
    close(cli_sock);
  }

  return 0;
}