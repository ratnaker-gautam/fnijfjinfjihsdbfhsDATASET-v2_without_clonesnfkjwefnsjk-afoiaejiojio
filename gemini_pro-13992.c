//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Let's open a connection to the world!
  int welcome_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (welcome_socket < 0) {
    perror("Unable to create socket. Are you sure your network is naughty?");
    exit(EXIT_FAILURE);
  }

  // Let's give our server a special address where it can be found.
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(8080);
  server_address.sin_addr.s_addr = INADDR_ANY;

  // Time to bind our server to that special address.
  if (bind(welcome_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
    perror("Failed to bind to that special address. Is it already taken?");
    exit(EXIT_FAILURE);
  }

  // Okay, our server is ready. Let's tell it to listen for connections.
  if (listen(welcome_socket, 5) < 0) {
    perror("Oops, our server isn't listening. Maybe it's too shy?");
    exit(EXIT_FAILURE);
  }

  // Now it's time for the main event! Let's keep listening for connections.
  printf("Our server is eagerly waiting for curious browsers to connect.\n");
  while (1) {
    // Let's see who's knocking at our door.
    int client_socket = accept(welcome_socket, NULL, NULL);
    if (client_socket < 0) {
      perror("Hmm, failed to accept that connection. Maybe our server is too picky?");
      continue;
    }

    // We've got a connection! Let's prepare a simple response to greet the client.
    char response[] = "HTTP/1.1 200 OK\nContent-Type: text/html\n\n<h1>Hello, curious browser!</h1>";

    // Okay, time to send our greeting to the client.
    if (send(client_socket, response, strlen(response), 0) < 0) {
      perror("Darn, failed to send our greeting. Maybe the client is not listening?");
      close(client_socket);
      continue;
    }

    // Alright, we're done with this client. Let's close the connection.
    close(client_socket);
  }

  // Our server has finished its job. Let's close the door.
  close(welcome_socket);

  return EXIT_SUCCESS;
}