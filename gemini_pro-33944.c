//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

#define MAX_LINE 1024

int main() {
  // Romeo's house
  int romeo_socket;
  struct sockaddr_in romeo_addr;

  // Juliet's house
  int juliet_socket;
  struct sockaddr_in juliet_addr;

  // Romeo's message
  char romeo_msg[MAX_LINE];

  // Juliet's reply
  char juliet_reply[MAX_LINE];

  // Create Romeo's socket
  romeo_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (romeo_socket == -1) {
    perror("Romeo: Couldn't create socket");
    exit(1);
  }

  // Set up Romeo's address
  romeo_addr.sin_family = AF_INET;
  romeo_addr.sin_port = htons(25);
  romeo_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Connect Romeo to Juliet's house
  if (connect(romeo_socket, (struct sockaddr *) &romeo_addr, sizeof(romeo_addr)) == -1) {
    perror("Romeo: Couldn't connect to Juliet");
    exit(1);
  }

  // Send Romeo's message to Juliet
  strcpy(romeo_msg, "From: Romeo@verona.com\nTo: Juliet@montague.com\nSubject: My heart belongs to thee\n\nMy dearest Juliet,\n\nI know that our families have been feuding for generations, but I cannot deny my love for you. I would give up all my worldly possessions to be with you.\n\nYours eternally,\nRomeo");
  if (send(romeo_socket, romeo_msg, strlen(romeo_msg), 0) == -1) {
    perror("Romeo: Couldn't send message to Juliet");
    exit(1);
  }

  // Wait for Juliet's reply
  if (recv(romeo_socket, juliet_reply, MAX_LINE, 0) == -1) {
    perror("Romeo: Couldn't receive reply from Juliet");
    exit(1);
  }

  // Print Juliet's reply
  printf("%s\n", juliet_reply);

  // Close Romeo's socket
  close(romeo_socket);

  return 0;
}