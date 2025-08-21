//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: introspective
/*
 * This program is a simple client-server application.
 * The server listens on a specified port for incoming connections.
 * When a client connects, the server sends a message to the client.
 * The client then sends a message back to the server.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// I am a macro for the size of a buffer.
#define BUFSIZE 1024

// I am a function that creates a socket.
int create_socket() {
  int sockfd;

  // I am creating a socket.
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  return sockfd;
}

// I am a function that binds a socket to a port.
void bind_socket(int sockfd, int port) {
  struct sockaddr_in server_addr;

  // I am setting the server address.
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(port);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  // I am binding the socket to the server address.
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind");
    exit(EXIT_FAILURE);
  }
}

// I am a function that listens for incoming connections on a socket.
void listen_socket(int sockfd) {
  // I am listening for incoming connections on the socket.
  if (listen(sockfd, 5) == -1) {
    perror("listen");
    exit(EXIT_FAILURE);
  }
}

// I am a function that accepts an incoming connection on a socket.
int accept_connection(int sockfd) {
  int client_sockfd;
  struct sockaddr_in client_addr;
  socklen_t client_addr_len;

  // I am accepting an incoming connection on the socket.
  client_addr_len = sizeof(client_addr);
  client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
  if (client_sockfd == -1) {
    perror("accept");
    exit(EXIT_FAILURE);
  }

  return client_sockfd;
}

// I am a function that sends a message to a socket.
void send_message(int sockfd, char *message) {
  // I am sending a message to the socket.
  if (send(sockfd, message, strlen(message), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }
}

// I am a function that receives a message from a socket.
int receive_message(int sockfd, char *buffer, int bufsize) {
  int n;

  // I am receiving a message from the socket.
  n = recv(sockfd, buffer, bufsize, 0);
  if (n == -1) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  return n;
}

// I am the main function.
int main(int argc, char **argv) {
  int server_sockfd, client_sockfd;
  char buffer[BUFSIZE];
  int n;

  // What am I doing?
  // I am creating a server socket.
  server_sockfd = create_socket();

  // What am I doing?
  // I am binding the server socket to the port.
  bind_socket(server_sockfd, PORT);

  // What am I doing?
  // I am listening for incoming connections on the server socket.
  listen_socket(server_sockfd);

  // What am I doing?
  // I am accepting an incoming connection on the server socket.
  client_sockfd = accept_connection(server_sockfd);

  // What am I doing?
  // I am sending a message to the client socket.
  send_message(client_sockfd, "Hello, world!\n");

  // What am I doing?
  // I am receiving a message from the client socket.
  n = receive_message(client_sockfd, buffer, BUFSIZE);
  if (n > 0) {
    // What am I doing?
    // I am printing the message from the client socket.
    printf("Received message: %s\n", buffer);
  }

  // What am I doing?
  // I am closing the client socket.
  close(client_sockfd);

  // What am I doing?
  // I am closing the server socket.
  close(server_sockfd);

  return 0;
}