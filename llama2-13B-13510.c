//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void) {
  int sock, cli_sock;
  struct sockaddr_in server, client;
  socklen_t clilen;
  char buffer[256];
  int convert;

  // Create a socket
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set up the server address
  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  // Bind the socket to the address and port
  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("Binding failed");
    exit(EXIT_FAILURE);
  }

  // Listen for incoming connections
  if (listen(sock, 3) < 0) {
    perror("Listening failed");
    exit(EXIT_FAILURE);
  }

  printf("Unit converter server listening on port %d...\n", PORT);

  while (1) {
    // Accept an incoming connection
    clilen = sizeof(client);
    cli_sock = accept(sock, (struct sockaddr *)&client, &clilen);
    if (cli_sock < 0) {
      perror("Accept failed");
      continue;
    }

    // Read the client's request
    read(cli_sock, buffer, 256);
    buffer[256] = '\0';
    printf("Client request: %s\n", buffer);

    // Convert the units and send the response
    if (strcmp(buffer, "convert") == 0) {
      convert = atoi(buffer + 8);
      if (convert < 0) {
        send(cli_sock, "Error: invalid value", 13, 0);
        close(cli_sock);
        continue;
      }

      switch (convert) {
        case 1:
          send(cli_sock, "1 meter is equal to 3.2808 feet.", 33, 0);
          break;
        case 2:
          send(cli_sock, "1 kilometer is equal to 0.621371 miles.", 32, 0);
          break;
        case 3:
          send(cli_sock, "1 gram is equal to 0.035274 ounces.", 29, 0);
          break;
        default:
          send(cli_sock, "Error: invalid unit code.", 19, 0);
          close(cli_sock);
          continue;
      }
    } else {
      send(cli_sock, "Invalid request.", 14, 0);
      close(cli_sock);
    }

    close(cli_sock);
  }

  return 0;
}