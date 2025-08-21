//GEMINI-pro DATASET v1.0 Category: Networking ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Let's open a gateway to the cyberspace!
  // First, we need a socket, like a door to the digital realm.
  int listen_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (listen_socket == -1) {
    perror("Socket creation failed! Time to call the cybercops!");
    return EXIT_FAILURE;
  }

  // Now, we need to tell our socket what address it should listen on.
  // Let's set up a welcoming committee on port 8080.
  struct sockaddr_in listen_address;
  memset(&listen_address, 0, sizeof(listen_address));
  listen_address.sin_family = AF_INET;
  listen_address.sin_port = htons(8080);
  listen_address.sin_addr.s_addr = htonl(INADDR_ANY);

  // And now, we bind our socket to the welcoming committee.
  // Let's hope someone shows up!
  int bind_result = bind(listen_socket, (struct sockaddr *)&listen_address, sizeof(listen_address));
  if (bind_result == -1) {
    perror("Binding failed! Time to fix our door!");
    return EXIT_FAILURE;
  }

  // Let's make our socket ready to accept connections.
  // We'll set it to listen for up to 5 pending connections.
  int listen_result = listen(listen_socket, 5);
  if (listen_result == -1) {
    perror("Listening failed! Are we out of bandwidth?");
    return EXIT_FAILURE;
  }

  // Now, let's wait for someone to knock on our door.
  // When they do, we'll open a new door just for them!
  struct sockaddr_in client_address;
  socklen_t client_address_len = sizeof(client_address);
  while (1) {
    int client_socket = accept(listen_socket, (struct sockaddr *)&client_address, &client_address_len);
    if (client_socket == -1) {
      perror("Accepting connection failed! Someone's trying to break in!");
      continue;
    }

    // We've got a visitor! Let's welcome them with open arms.
    char welcome_message[] = "Welcome, traveler! What can we do for you today?\n";
    send(client_socket, welcome_message, strlen(welcome_message), 0);

    // Now, let's listen to what they have to say.
    // We'll give them a buffer of 1024 bytes to play with.
    char buffer[1024];
    int recv_result = recv(client_socket, buffer, sizeof(buffer), 0);
    if (recv_result == -1) {
      perror("Receiving data failed! Did they lose their voice?");
      close(client_socket);
      continue;
    }

    // And finally, let's show them what we've got!
    // We'll echo back their message to prove we're listening.
    send(client_socket, buffer, strlen(buffer), 0);

    // Now, let's say goodbye and close the door behind them.
    // We'll always be here, ready to welcome them back!
    close(client_socket);
  }

  // And that's it! We've created a simple yet powerful echo server.
  // Now, go forth and conquer the digital realm, young hacker! :)
  return EXIT_SUCCESS;
}