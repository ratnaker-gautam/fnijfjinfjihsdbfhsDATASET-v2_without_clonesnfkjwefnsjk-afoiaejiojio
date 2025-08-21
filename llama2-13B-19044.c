//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void) {
  // Declare our port scanner superhero
  struct sockaddr_in port_hero;

  // Create our trusty sidekick socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("SIDEKICK SOCKET FAILED");
    exit(EXIT_FAILURE);
  }

  // Set up our port scanner's cape (IP address)
  port_hero.sin_family = AF_INET;
  port_hero.sin_port = htons(0);
  port_hero.sin_addr.s_addr = INADDR_ANY;

  // Start our port scanning adventure
  printf("Scanning ports... (press Ctrl+C to escape)\n");
  for (int i = 0; i < PORT_RANGE; i++) {
    // Connect to a random port
    port_hero.sin_port = htons(i + 1);
    connect(sock, (struct sockaddr *)&port_hero, sizeof(port_hero));

    // Ask the port if it's feeling festive
    send(sock, " Festive? 🎉🍻🎊", 13, 0);

    // Listen for the port's response
    char buffer[1024];
    recv(sock, buffer, 1024, 0);

    // Print the port's response (or lack thereof)
    printf("Port %d says: %s\n", i + 1, buffer);

    // If the port is feeling festive, give it a virtual high-five
    if (strstr(buffer, "🎉")) {
      printf("👏 Port %d, you're a party animal! 🎉\n", i + 1);
    }
  }

  // Return our port scanner superhero to their secret lair
  close(sock);
  return 0;
}