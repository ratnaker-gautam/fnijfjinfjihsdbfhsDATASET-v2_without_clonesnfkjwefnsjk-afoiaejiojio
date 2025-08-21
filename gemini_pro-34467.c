//GEMINI-pro DATASET v1.0 Category: Networking ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // The dreaming socket, an ethereal portal through the cosmic void.
  int s = socket(AF_INET, SOCK_STREAM, 0);
  if (s == -1) {
    perror("The ethereal void rejects our presence.");
    return EXIT_FAILURE;
  }

  // The celestial address, a guiding star in the infinite expanse.
  struct sockaddr_in servaddr;
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(54321);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  // The mystical connection, a bridge between realms.
  if (connect(s, (const struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
    perror("The bridge between realms trembles and dissolves.");
    return EXIT_FAILURE;
  }

  // The enigmatic message, a whisper echoing through the cosmic ether.
  char *message = "The stars have aligned, and the secrets of the universe unfold.";

  // The ethereal transmission, a ripple in the fabric of existence.
  if (send(s, message, strlen(message), 0) == -1) {
    perror("Our words vanish into the cosmic abyss.");
    return EXIT_FAILURE;
  }

  // The cosmic response, an echo from the depths of infinity.
  char buffer[1024];
  if (recv(s, buffer, sizeof(buffer), 0) == -1) {
    perror("The void remains silent, its secrets forever concealed.");
    return EXIT_FAILURE;
  }

  // The decrypted message, a revelation from the celestial realm.
  printf("%s\n", buffer);

  // The ethereal farewell, a gentle severance of the cosmic connection.
  if (close(s) == -1) {
    perror("The bridge between realms fades into the cosmic night.");
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}