//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
  int sock, cli_sock;
  struct sockaddr_in server, client;
  socklen_t client_len = sizeof(client);
  char buffer[BUFFER_SIZE];

  // Create the server socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(1);
  }

  // Set address and port number
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(1);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(1);
  }

  printf("Server listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    cli_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (cli_sock < 0) {
      perror("Accept failed");
      exit(1);
    }

    // Read message from client
    read(cli_sock, buffer, BUFFER_SIZE);
    printf("Received message from client: %s\n", buffer);

    // Generate a random response message
    srand(time(NULL));
    int random_message_len = rand() % 100 + 1;
    char *random_message = malloc(random_message_len);
    for (int i = 0; i < random_message_len; i++) {
      random_message[i] = 'a' + (rand() % 26);
    }
    printf("Sending response message to client: %s\n", random_message);

    // Write the response message to the client
    write(cli_sock, random_message, random_message_len);

    // Free the memory allocated for the response message
    free(random_message);

    // Close the client socket
    close(cli_sock);
  }

  return 0;
}