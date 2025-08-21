//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Greetings, curious traveler! Welcome to my humble attempt at a POP3 client.
  // Let's embark on a journey through the intricacies of the POP3 protocol.

  // First, let's create a socket to establish communication with the POP3 server.
  int client_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (client_socket == -1) {
    perror("Socket creation failed");
    return EXIT_FAILURE;
  }

  // Now, let's gather the necessary information to connect to the server.
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(110); // Standard POP3 port
  server_address.sin_addr.s_addr = inet_addr("127.0.0.1"); // Localhost for demonstration purposes

  // Attempt to connect to the server.
  if (connect(client_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("Connection failed");
    close(client_socket);
    return EXIT_FAILURE;
  }

  // Success! We're now connected to the server. Let's send the initial greeting.
  char greeting[1024];
  if (recv(client_socket, greeting, sizeof(greeting), 0) == -1) {
    perror("Receiving greeting failed");
    close(client_socket);
    return EXIT_FAILURE;
  }

  // Inspect the server's greeting.
  printf("Server greeting: %s", greeting);

  // Now, let's authenticate using the USER and PASS commands.
  char username[] = "curious_user";
  char password[] = "secret_password";

  char command[1024];
  sprintf(command, "USER %s\r\n", username);
  if (send(client_socket, command, strlen(command), 0) == -1) {
    perror("Sending username failed");
    close(client_socket);
    return EXIT_FAILURE;
  }

  char response[1024];
  if (recv(client_socket, response, sizeof(response), 0) == -1) {
    perror("Receiving username response failed");
    close(client_socket);
    return EXIT_FAILURE;
  }

  printf("Username response: %s", response);

  sprintf(command, "PASS %s\r\n", password);
  if (send(client_socket, command, strlen(command), 0) == -1) {
    perror("Sending password failed");
    close(client_socket);
    return EXIT_FAILURE;
  }

  if (recv(client_socket, response, sizeof(response), 0) == -1) {
    perror("Receiving password response failed");
    close(client_socket);
    return EXIT_FAILURE;
  }

  printf("Password response: %s", response);

  // Authentication complete! Let's check for any new messages.
  sprintf(command, "LIST\r\n");
  if (send(client_socket, command, strlen(command), 0) == -1) {
    perror("Sending LIST command failed");
    close(client_socket);
    return EXIT_FAILURE;
  }

  char message_list[10240];
  int received_bytes = recv(client_socket, message_list, sizeof(message_list), 0);
  if (received_bytes == -1) {
    perror("Receiving message list failed");
    close(client_socket);
    return EXIT_FAILURE;
  }

  // Parse the message list and print out the details of each message.
  char *message_info = strtok(message_list, "\r\n");
  while (message_info != NULL) {
    printf("Message info: %s\n", message_info);

    // Extract the message number and size.
    char *message_number = strtok(message_info, " ");
    char *message_size = strtok(NULL, " ");

    printf("Message number: %s, Message size: %s\n", message_number, message_size);

    message_info = strtok(NULL, "\r\n");
  }

  // Let's retrieve the first message.
  sprintf(command, "RETR 1\r\n");
  if (send(client_socket, command, strlen(command), 0) == -1) {
    perror("Sending RETR command failed");
    close(client_socket);
    return EXIT_FAILURE;
  }

  char message_content[10240];
  received_bytes = recv(client_socket, message_content, sizeof(message_content), 0);
  if (received_bytes == -1) {
    perror("Receiving message content failed");
    close(client_socket);
    return EXIT_FAILURE;
  }

  printf("Message content:\n%s", message_content);

  // Time to bid farewell to the server.
  sprintf(command, "QUIT\r\n");
  if (send(client_socket, command, strlen(command), 0) == -1) {
    perror("Sending QUIT command failed");
    close(client_socket);
    return EXIT_FAILURE;
  }

  if (recv(client_socket, response, sizeof(response), 0) == -1) {
    perror("Receiving goodbye response failed");
    close(client_socket);
    return EXIT_FAILURE;
  }

  printf("Goodbye response: %s", response);

  // Close the socket connection and say our goodbyes.
  close(client_socket);
  printf("Connection closed. Farewell, POP3 server!\n");

  return EXIT_SUCCESS;
}