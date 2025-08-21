//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: mind-bending
// Step into the labyrinth of email, where SMTP reigns supreme.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Socketry: Where bytes dance and connections intertwine.
int socket_meld(int domain, int type, int protocol) {
  int socket_handle = socket(domain, type, protocol);
  if (socket_handle == -1) {
    lament("Socketry failed, leaving you stranded in the digital void.");
  }
  return socket_handle;
}

// Connect to the mystic realms of SMTP servers.
int connect_to_server(int socket_handle, const char* server_address, int port) {
  struct sockaddr_in server_den;
  server_den.sin_family = AF_INET;
  server_den.sin_addr.s_addr = inet_addr(server_address);
  server_den.sin_port = htons(port);

  int connection_status = connect(socket_handle, (struct sockaddr*)&server_den, sizeof(server_den));
  if (connection_status == -1) {
    lament("Connection failed, leaving you lost in the depths of the internet.");
  }
  return connection_status;
}

// Greet the SMTP server, forging a bond of communication.
void greet_server(int socket_handle) {
  char hello[] = "HELO localhost";
  send_command(socket_handle, hello);
  receive_response(socket_handle);
}

// Send an email, traversing the digital labyrinth like a cyber messenger.
void send_email(int socket_handle, const char* from, const char* to, const char* subject, const char* body) {
  char mail_from[256];
  sprintf(mail_from, "MAIL FROM: %s", from);
  send_command(socket_handle, mail_from);
  receive_response(socket_handle);

  char rcpt_to[256];
  sprintf(rcpt_to, "RCPT TO: %s", to);
  send_command(socket_handle, rcpt_to);
  receive_response(socket_handle);

  send_command(socket_handle, "DATA");
  receive_response(socket_handle);

  char message[1024];
  sprintf(message, "From: %s\nTo: %s\nSubject: %s\n\n%s", from, to, subject, body);
  send_message(socket_handle, message);

  send_command(socket_handle, ".");
  receive_response(socket_handle);
}

// Send a command, like a whisper in the digital void.
void send_command(int socket_handle, const char* command) {
  send(socket_handle, command, strlen(command), 0);
  printf("Sent: %s\n", command);
}

// Receive a response, like a cryptic message from the digital realm.
void receive_response(int socket_handle) {
  char response[1024];
  int response_length = recv(socket_handle, response, sizeof(response), 0);
  if (response_length == -1) {
    lament("Response lost in the digital abyss, leaving you in uncertainty.");
  }
  response[response_length] = '\0';
  printf("Received: %s\n", response);
}

// Send a message, like a boat carrying words across the digital sea.
void send_message(int socket_handle, const char* message) {
  send(socket_handle, message, strlen(message), 0);
  printf("Sent: %s\n", message);
}

// Lament over errors, like a digital bard mourning lost data.
void lament(const char* message) {
  fprintf(stderr, "Error: %s\n", message);
  exit(EXIT_FAILURE);
}

// Main function: The weaver of email threads.
int main() {
  // Prepare to send an email, like a modern-day scribe.
  const char* from = "sender@example.com";
  const char* to = "receiver@example.com";
  const char* subject = "A Message from the Digital Realm";
  const char* body = "Greetings from the ethereal halls of cyberspace.";

  // Open a socket to the SMTP server, like a gateway to the digital realm.
  int socket_handle = socket_meld(AF_INET, SOCK_STREAM, 0);

  // Connect to the SMTP server, forging a bond of communication.
  connect_to_server(socket_handle, "127.0.0.1", 25);

  // Greet the SMTP server, like two ships passing in the digital night.
  greet_server(socket_handle);

  // Send an email, like a missive traveling through the digital ether.
  send_email(socket_handle, from, to, subject, body);

  // Close the socket, like a door shutting behind you in the digital realm.
  close(socket_handle);

  return 0;
}