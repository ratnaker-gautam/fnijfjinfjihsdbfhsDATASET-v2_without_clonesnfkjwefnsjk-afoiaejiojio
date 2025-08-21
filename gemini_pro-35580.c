//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: Romeo and Juliet
// Romeo, a young Montague, is smitten with Juliet, a fair Capulet.
// This code snippet plays out their timeless tragedy using a SMTP client.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// The port used for SMTP communication.
#define SMTP_PORT 25

// Romeo's opening lines to Juliet.
char *romeo_opening = "To thee, my fair Juliet, I send this message.";

// Juliet's heart-wrenching reply to Romeo.
char *juliet_reply = "My dearest Romeo, thy words ignite a flame within me.";

// The SMTP server's address.
char *smtp_server = "smtp.example.com";

int main() {
  // Create a socket for communication with the SMTP server.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    return -1;
  }

  // Specify the SMTP server's address and port.
  struct sockaddr_in serv_addr;
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(SMTP_PORT);
  serv_addr.sin_addr.s_addr = inet_addr(smtp_server);

  // Connect to the SMTP server.
  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error connecting to SMTP server");
    return -1;
  }

  // Send Romeo's opening lines to Juliet.
  if (send(sockfd, romeo_opening, strlen(romeo_opening), 0) < 0) {
    perror("Error sending Romeo's opening lines");
    return -1;
  }

  // Receive Juliet's reply to Romeo.
  char buffer[1024];
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("Error receiving Juliet's reply");
    return -1;
  }

  // Print Juliet's reply to the console.
  printf("%s\n", buffer);

  // Close the socket connection.
  close(sockfd);

  return 0;
}