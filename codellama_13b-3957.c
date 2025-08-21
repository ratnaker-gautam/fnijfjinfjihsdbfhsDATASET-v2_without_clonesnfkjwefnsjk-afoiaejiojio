//Code Llama-13B DATASET v1.0 Category: Building a IMAP Client ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define PORT 143
#define BUFFER_SIZE 1024
#define MAX_COMMAND_LENGTH 100

int main(int argc, char *argv[]) {
  if (argc != 3) {
    printf("Usage: %s <host> <email_address>\n", argv[0]);
    return 1;
  }

  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    return 1;
  }

  // Setup the server address
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = inet_addr(argv[1]);

  // Connect to the server
  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    return 1;
  }

  // Send the login command
  char command[MAX_COMMAND_LENGTH];
  snprintf(command, MAX_COMMAND_LENGTH, "LOGIN %s\r\n", argv[2]);
  send(sock, command, strlen(command), 0);

  // Send the STATUS command
  snprintf(command, MAX_COMMAND_LENGTH, "STATUS INBOX (UIDNEXT)\r\n");
  send(sock, command, strlen(command), 0);

  // Receive the response
  char buffer[BUFFER_SIZE];
  recv(sock, buffer, BUFFER_SIZE, 0);

  // Parse the response
  char *uidnext = strtok(buffer, " ");
  if (uidnext != NULL) {
    printf("UIDNEXT: %s\n", uidnext);
  } else {
    printf("Failed to parse UIDNEXT\n");
  }

  // Close the socket
  close(sock);

  return 0;
}