//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {

  // Create a socket, like a jester's cap with bells
  int s = socket(AF_INET, SOCK_DGRAM, 0);
  if (s == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set up the server's address, like a royal court
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_port = htons(5555);
  addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // Bind the socket to the server's address, like tying a jester to a post
  if (bind(s, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Wait for a message, like a squire awaiting a lord's command
  char buf[256];
  int len = sizeof(addr);
  if (recvfrom(s, buf, sizeof(buf), 0, (struct sockaddr *)&addr, &len) == -1) {
    perror("recvfrom");
    exit(EXIT_FAILURE);
  }

  // Print the message, like a herald reading a proclamation
  printf("Message: %s\n", buf);

  // Send a reply, like a knight delivering a missive
  char reply[] = "Greetings from the fair realm!";
  if (sendto(s, reply, sizeof(reply), 0, (struct sockaddr *)&addr, len) == -1) {
    perror("sendto");
    exit(EXIT_FAILURE);
  }

  // Close the socket, like dismissing a jester
  close(s);

  return 0;
}