//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: futuristic
// Embark on a cosmic voyage through the ether, intrepid traveler!
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// The celestial expanse of interstellar communication
#define PORT 8080
#define BUFFER_SIZE 1024

// Our interstellar vessel, ready to traverse the digital realm
int main() {
  // Initiate a warp drive for our socket
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    puts("Warp drive malfunction! Could not establish a socket.");
    return EXIT_FAILURE;
  }

  // Configure our destination coordinates
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(PORT);

  // Engage the subspace transceiver
  if (bind(server_fd, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
    puts("Unable to establish subspace communication. Terminating mission.");
    return EXIT_FAILURE;
  }

  // Prepare for incoming signals
  listen(server_fd, 3);

  // Await messages from distant realms
  while (1) {
    // Welcome aboard, fellow voyager!
    struct sockaddr_in client_address;
    socklen_t client_address_size = sizeof(client_address);
    int client_fd = accept(server_fd, (struct sockaddr *) &client_address, &client_address_size);
    if (client_fd < 0) {
      puts("Incoming transmission failed. Unable to establish connection.");
      continue;
    }

    // Parse the cosmic whispers
    char buffer[BUFFER_SIZE] = {0};
    recv(client_fd, buffer, BUFFER_SIZE, 0);

    // Decode the celestial script
    printf("Received transmission from: %s\n", inet_ntoa(client_address.sin_addr));
    printf("Cosmic whispers: %s\n", buffer);

    // Transmit a response to the distant stars
    char response[] = "Acknowledged, fellow traveler. Your message has been received.";
    send(client_fd, response, strlen(response), 0);

    // Farewell, intrepid voyager
    close(client_fd);
  }

  // Return to our home dimension
  close(server_fd);
  return EXIT_SUCCESS;
}