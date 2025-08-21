//GEMINI-pro DATASET v1.0 Category: Networking ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

// A royal decree to create a socket, our trusty steed
int CreateSocket(int address_family, int socket_type, int protocol) {
  int socket_descriptor = socket(address_family, socket_type, protocol);
  if (socket_descriptor == -1) {
    fprintf(stderr, "Our socket hath failed us!\n");
    exit(EXIT_FAILURE);
  }
  return socket_descriptor;
}

// A royal proclamation for binding our socket to an address
int BindSocket(int socket_descriptor, struct sockaddr *address, int address_length) {
  int bind_result = bind(socket_descriptor, address, address_length);
  if (bind_result == -1) {
    fprintf(stderr, "Our socket hath refused to bind!\n");
    exit(EXIT_FAILURE);
  }
  return bind_result;
}

// A majestic function to listen for incoming messages
int ListenSocket(int socket_descriptor, int backlog) {
  int listen_result = listen(socket_descriptor, backlog);
  if (listen_result == -1) {
    fprintf(stderr, "Our socket hath failed to hear the call!\n");
    exit(EXIT_FAILURE);
  }
  return listen_result;
}

// A royal command to accept an incoming connection
int AcceptConnection(int socket_descriptor) {
  struct sockaddr_in client_address;
  socklen_t client_address_length = sizeof(client_address);
  int client_socket_descriptor = accept(socket_descriptor, (struct sockaddr *)&client_address, &client_address_length);
  if (client_socket_descriptor == -1) {
    fprintf(stderr, "Our socket hath failed to accept the connection!\n");
    exit(EXIT_FAILURE);
  }
  return client_socket_descriptor;
}

// A noble function to send a royal message
int SendMessage(int socket_descriptor, const char *message, int message_length) {
  int send_result = send(socket_descriptor, message, message_length, 0);
  if (send_result == -1) {
    fprintf(stderr, "Our message hath failed to reach its destination!\n");
    exit(EXIT_FAILURE);
  }
  return send_result;
}

// A loyal function to receive a royal message
int ReceiveMessage(int socket_descriptor, char *buffer, int buffer_length) {
  int receive_result = recv(socket_descriptor, buffer, buffer_length, 0);
  if (receive_result == -1) {
    fprintf(stderr, "Our socket hath failed to heed the message!\n");
    exit(EXIT_FAILURE);
  }
  return receive_result;
}

// A royal main function to carry out our bidding
int main(int argc, char **argv) {
  // The server's IP address and port, the gateway to our realm
  const char *ip_address = "127.0.0.1";
  const int port = 8080;

  // Creating our royal socket, a loyal steed to serve our needs
  int server_socket_descriptor = CreateSocket(AF_INET, SOCK_STREAM, 0);

  // Binding our socket to the address, establishing our presence in the realm
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = inet_addr(ip_address);
  server_address.sin_port = htons(port);
  BindSocket(server_socket_descriptor, (struct sockaddr *)&server_address, sizeof(server_address));

  // Hark! The socket is ready to listen for incoming messages
  ListenSocket(server_socket_descriptor, 10);

  // We shall await messages from our loyal subjects
  while (1) {
    // A loyal client hath approached our doorstep
    int client_socket_descriptor = AcceptConnection(server_socket_descriptor);

    // The message, a royal proclamation from a faraway land
    char message[1024];
    int message_length = ReceiveMessage(client_socket_descriptor, message, sizeof(message));

    // The message hath arrived! Let us display it for all to see
    printf("Message from a distant realm: %s\n", message);

    // A royal response, crafted with the utmost care
    const char *response = "Thy message hath been received with great honor!";
    SendMessage(client_socket_descriptor, response, strlen(response));
  }
  
  // We have fulfilled our duty, the realm hath been served
  return EXIT_SUCCESS;
}