//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 5555

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock, client_sock;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char buffer[BUFFER_SIZE];

  // Create the server socket
  if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket creation failed");
    exit(1);
  }

  // Set up the server address
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Bind the server socket
  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 5) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    if ((client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len)) < 0) {
      perror("accept failed");
      continue;
    }

    // Read data from the client
    read(client_sock, buffer, BUFFER_SIZE);

    // Check if the client has disconnected
    if (buffer[0] == 'q') {
      close(client_sock);
      continue;
    }

    // Send a bullet back to the client
    char *bullet = "Bullet received!";
    send(client_sock, bullet, strlen(bullet), 0);

    // Check if the client has been hit
    if (strstr(buffer, "HIT") != NULL) {
      close(client_sock);
    }
  }

  close(sock);
  return 0;
}