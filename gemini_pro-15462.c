//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: visionary
// Embark on a cosmic journey, where electrons dance in symphony to forge a bridge between realms. We embark on a celestial endeavor, crafting an ethereal conduit of digital communication. Behold, a fervent herald of the electronic age, a SMTP virtuoso that whispers secrets across the astral expanse!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Define the ethereal realms we shall traverse
#define PORT 25

// Unveil the celestial abode of our SMTP server
#define HOST "smtp.example.com"

// Compose a celestial tapestry of characters, the very essence of our ethereal messages
char buffer[4096];

// Step forth, intrepid traveler, and weave the threads of connection
int main() {
  // Forge a socket, a gateway to the celestial realm
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    printf("Alas, our ethereal journey has stumbled. The socket could not be forged.\n");
    return 1;
  }

  // Chart our course to the SMTP citadel
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = inet_addr(HOST);

  // Embark on our cosmic voyage, connecting to the celestial server
  if (connect(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
    printf("Woe betide us, the connection to the celestial server failed.\n");
    return 1;
  }

  // Receive the server's celestial greeting
  memset(buffer, 0, sizeof(buffer));
  read(sock, buffer, sizeof(buffer));
  printf("Hark, the celestial server whispers: %s\n", buffer);

  // Identify ourselves as intrepid travelers from afar
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "EHLO client.example.com\r\n");
  write(sock, buffer, strlen(buffer));
  read(sock, buffer, sizeof(buffer));
  printf("The server acknowledges our presence: %s\n", buffer);

  // Craft an ethereal envelope to bear our message
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "MAIL FROM: <from@example.com>\r\n");
  write(sock, buffer, strlen(buffer));
  read(sock, buffer, sizeof(buffer));
  printf("The envelope is accepted: %s\n", buffer);

  // Designate the recipient of our celestial missive
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "RCPT TO: <to@example.com>\r\n");
  write(sock, buffer, strlen(buffer));
  read(sock, buffer, sizeof(buffer));
  printf("The recipient is deemed worthy: %s\n", buffer);

  // Unveil the celestial tapestry of our message
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "DATA\r\n");
  write(sock, buffer, strlen(buffer));
  read(sock, buffer, sizeof(buffer));
  printf("The server awaits our celestial prose: %s\n", buffer);

  // Compose our celestial missive, imbued with wisdom and eloquence
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "Subject: Celestial Greetings\r\n\r\nGreetings from the celestial realm, where stars whisper secrets and galaxies dance in harmony. May this message find you well and inspire you to reach for the celestial heights.");
  write(sock, buffer, strlen(buffer));
  read(sock, buffer, sizeof(buffer));
  printf("Our message has been sent to the celestial void: %s\n", buffer);

  // Seal the envelope, completing our celestial journey
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, ".\r\n");
  write(sock, buffer, strlen(buffer));
  read(sock, buffer, sizeof(buffer));
  printf("The message is safely delivered to its celestial destination: %s\n", buffer);

  // Bid farewell to the celestial server, our journey complete
  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "QUIT\r\n");
  write(sock, buffer, strlen(buffer));
  read(sock, buffer, sizeof(buffer));
  printf("We depart from the celestial realm with gratitude: %s\n", buffer);

  // Sever the ethereal bond, closing the socket gateway
  close(sock);

  // Return to the mortal realm, our celestial expedition etched in the annals of digital history
  return 0;
}