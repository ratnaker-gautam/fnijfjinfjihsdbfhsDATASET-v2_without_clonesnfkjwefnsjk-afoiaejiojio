//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

// A sinister plot has been unearthed by the renowned detective, Sherlock Holmes, involving a nefarious organization's use of unencrypted emails. To thwart their nefarious plans, Holmes has devised a cunning plan to intercept and decipher their messages.

// Enter the intrepid Watson, tasked with crafting a cunning SMTP client that will act as a beacon of hope in the murky depths of the digital world.

// Watson, our keen-eyed observer, will begin by establishing a surreptitious connection with the SMTP server, a veritable lair of secrets.

int main() {
  // Holmes begins his investigation by establishing a connection with the encryptedSMTP server.

  int sockfd, port = 25;
  struct sockaddr_in servaddr;

  // Watson, the loyal assistant, materializes a socket, the conduit through which communication shall flow.
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    printf("Watson, our attempt to establish a connection has failed.");
    return 1;
  }
  // Holmes, with his meticulous nature, prepares the server's address, a beacon guiding us towards our destination.
  bzero(&servaddr, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(port);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Watson, ever the steadfast companion, connects the socket to the server, forging an unbreakable bond.
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    printf("Watson, our connection attempt has been thwarted.");
    return 1;
  }

  // Holmes, the master of disguise, sends the initial greeting, a clandestine handshake in the realm of digital communication.
  char buffer[1024];
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("%s", buffer);
  sprintf(buffer, "HELO mycroft.example.com\r\n");
  send(sockfd, buffer, strlen(buffer), 0);
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("%s", buffer);

  // Watson, the meticulous chronicler, carefully records the server's response, a testament to their successful introduction.

  // Holmes, with a keen eye for detail, identifies the nefarious organization's email address, the key to unraveling their sinister plot.
  char *email = " Moriarty@example.com";

  // Watson, the ever-reliable assistant, dutifully sends the email address to the server, a crucial step in Holmes's grand scheme.
  sprintf(buffer, "MAIL FROM: %s\r\n", email);
  send(sockfd, buffer, strlen(buffer), 0);
  recv(sockfd, buffer, sizeof(buffer), 0);

  // Holmes, the cunning strategist, selects a target email address, a pawn in his elaborate game of deception.
  char *target_email = " Watson@example.com";

  // Watson, the unwavering ally, obediently sends the target email address to the server, further ensnaring the organization in Holmes's web of intrigue.
  sprintf(buffer, "RCPT TO: %s\r\n", target_email);
  send(sockfd, buffer, strlen(buffer), 0);
  recv(sockfd, buffer, sizeof(buffer), 0);

  // Holmes, the master of deception, composes a cunning message, a bait to lure the organization into revealing their secrets.
  char *message = "My dear Watson,\n\nI have uncovered a plot of grave danger. Moriarty is planning to...\n\nYours faithfully,\nSherlock Holmes";

  // Watson, the loyal scribe, dutifully sends the message to the server, a catalyst for the organization's downfall.
  sprintf(buffer, "DATA\r\n");
  send(sockfd, buffer, strlen(buffer), 0);
  recv(sockfd, buffer, sizeof(buffer), 0);
  sprintf(buffer, "%s\r\n.\r\n", message);
  send(sockfd, buffer, strlen(buffer), 0);

  // Holmes, the triumphant victor, bids farewell to the server, a testament to his unparalleled cunning.
  sprintf(buffer, "QUIT\r\n");
  send(sockfd, buffer, strlen(buffer), 0);

  // Watson, the faithful chronicler, dutifully records the server's response, a resounding confirmation of their success.
  recv(sockfd, buffer, sizeof(buffer), 0);
  printf("%s", buffer);
  // Holmes, the enigmatic detective, concludes his investigation, leaving behind a trail of shattered plots and unmasked secrets.

  // Watson, the ever-present companion, closes the connection, severing the ties that bound them to the digital realm.

  // The nefarious organization, their plans in shambles, is left to ponder the brilliance of Sherlock Holmes, forever haunted by the specter of his unwavering determination.

  close(sockfd);

  return 0;
}