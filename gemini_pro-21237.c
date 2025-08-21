//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

// All hail, the mighty web server king!
typedef struct {
  int socket;
  struct sockaddr_in addr;
} WebServer;

// Get ready to socket like a pro!
WebServer create_web_server(int port) {
  WebServer server;

  // Create a socket, the gateway to the web world!
  server.socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server.socket == -1) {
    perror("Socket creation failed!");
    exit(1);
  }

  // Set up the server's address, like a digital beacon!
  memset(&server.addr, 0, sizeof(server.addr));
  server.addr.sin_family = AF_INET;
  server.addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server.addr.sin_port = htons(port);

  // Bind the socket to the address, connecting them like star-crossed lovers!
  if (bind(server.socket, (struct sockaddr *)&server.addr, sizeof(server.addr)) == -1) {
    perror("Socket binding failed!");
    exit(1);
  }

  // Ready to listen! The server transforms into a digital receptionist.
  if (listen(server.socket, 10) == -1) {
    perror("Socket listening failed!");
    exit(1);
  }

  return server;
}

// Say hello to the world, one connection at a time!
void handle_connection(WebServer server) {
  // Dance with a client! Accept its connection like a virtual handshake.
  int client_socket = accept(server.socket, NULL, NULL);
  if (client_socket == -1) {
    perror("Connection acceptance failed!");
    exit(1);
  }

  // Prepare a response, a digital masterpiece!
  char response[] = "HTTP/1.1 200 OK\r\n\r\nHello, world!\n";
  int response_length = strlen(response);

  // Send the response, like a virtual messenger delivering a digital postcard!
  int sent_bytes = send(client_socket, response, response_length, 0);
  if (sent_bytes != response_length) {
    perror("Response sending failed!");
    exit(1);
  }

  // Close the connection, ending the digital encounter.
  close(client_socket);
}

int main() {
  // Create the web server, the gatekeeper of the digital realm!
  WebServer server = create_web_server(8080);

  // Loop forever, endlessly welcoming connections like a tireless digital host!
  while (1) {
    handle_connection(server);
  }

  return 0;
}