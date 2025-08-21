//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock, cli_sock;
  struct sockaddr_in server, cli_server;
  socklen_t cli_len = sizeof(cli_server);
  char buffer[256];
  char message[256];
  char word[256];
  int error;

  // Create the server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the server socket
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    if ((cli_sock = accept(sock, (struct sockaddr *)&cli_server, &cli_len)) < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    // Read the message from the client
    read(cli_sock, buffer, 256);

    // Check for the word to be spelled
    word[0] = buffer[0];
    for (int i = 1; i < strlen(buffer); i++) {
      if (buffer[i] == ' ' || buffer[i] == '\n') {
        word[i] = 0;
      } else {
        word[i] = buffer[i];
      }
    }

    // Send the word to the client for spelling correction
    send(cli_sock, word, strlen(word), 0);

    // Receive the corrected word from the client
    read(cli_sock, message, 256);

    // Print the corrected word
    printf("Corrected word: %s\n", message);

    // Close the client socket
    close(cli_sock);
  }

  return 0;
}