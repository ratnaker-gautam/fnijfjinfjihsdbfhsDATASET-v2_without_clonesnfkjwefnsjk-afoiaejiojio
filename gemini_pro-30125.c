//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: Romeo and Juliet
// Where Romeo and Juliet meet,
// The fair Verona, our web street.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

// Romeo's heart, the server socket,
// Listens for Juliet's gentle knock.
int server_socket = 0;

// Juliet's voice, the client socket,
// Awaiting Romeo's sweet sonnets.
int client_socket = 0;

// Messenger, carrying Juliet's woes,
// The buffer where requests repose.
char buffer[1024] = {0};

// Romeo's words, the HTTP response,
// A symphony of bytes in love's embrace.
char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>My dearest Juliet, thy love doth fill my soul</h1></body></html>\r\n";

int main() {
  // Create Verona's meeting place,
  // Where Romeo and Juliet shall embrace.
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Set the rendezvous point,
  // Where Romeo awaits Juliet's pleasant joynt.
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(8080);

  // Bind Romeo to the trysting place,
  // Eagerly awaiting Juliet's graceful grace.
  if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
    perror("Bind failed");
    exit(EXIT_FAILURE);
  }

  // Romeo listens, his heart aflame,
  // For Juliet's voice to call his name.
  if (listen(server_socket, 3) < 0) {
    perror("Listen failed");
    exit(EXIT_FAILURE);
  }

  // While fate allows, Romeo shall wait,
  // For Juliet's message to seal their fate.
  while (1) {
    // Accept Juliet's gentle plea,
    // A connection request, a love decree.
    client_socket = accept(server_socket, NULL, NULL);
    if (client_socket < 0) {
      perror("Accept failed");
      exit(EXIT_FAILURE);
    }

    // Read Juliet's words, her heart's desire,
    // The request that sets Romeo's soul afire.
    read(client_socket, buffer, sizeof(buffer));

    // Romeo responds with love's embrace,
    // The HTTP response, a sonnet's grace.
    write(client_socket, response, strlen(response));

    // Close the connection, a brief farewell,
    // Until the next exchange, their love shall dwell.
    close(client_socket);
  }

  // When fate's cruel hand doth intervene,
  // Romeo and Juliet's love shall end.
  close(server_socket);

  return 0;
}