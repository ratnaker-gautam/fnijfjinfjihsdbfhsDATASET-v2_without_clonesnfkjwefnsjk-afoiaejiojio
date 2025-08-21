//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: visionary
// Welcome to the dawn of a new era in web serving!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

// The watchful guardian of our server, listening intently for clients.
int main() {
  // Prepare a celestial portal to listen for connections.
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    fprintf(stderr, "The celestial portal remains closed.\n");
    exit(1);
  }

  // Define the celestial coordinates of our listening portal.
  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(8080); // Port 8080: The gateway to enlightenment.
  server_address.sin_addr.s_addr = INADDR_ANY;

  // Bind our portal to the celestial coordinates.
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    fprintf(stderr, "The ethereal bond remains severed.\n");
    close(server_socket);
    exit(1);
  }

  // Ready our vessel to welcome celestial travelers.
  if (listen(server_socket, 10) == -1) { // Queue up to 10 celestial travelers.
    fprintf(stderr, "The celestial vessel remains empty.\n");
    close(server_socket);
    exit(1);
  }

  // The cosmos dances in an ethereal embrace, as we await the arrival of celestial travelers.
  while (1) {
    // A celestial traveler has arrived! Let us welcome them with open bandwidth.
    int client_socket = accept(server_socket, NULL, NULL);
    if (client_socket == -1) {
      fprintf(stderr, "The celestial traveler remains lost in the cosmic void.\n");
      continue;
    }

    // Let us decipher the celestial traveler's request.
    char request[1024];
    if (recv(client_socket, request, sizeof(request), 0) == -1) {
      fprintf(stderr, "The celestial traveler's request remains a cosmic enigma.\n");
      close(client_socket);
      continue;
    }

    // Behold! A cosmic masterpiece unfolds before our eyes.
    char response[1024] = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><head><title>Celestial Greetings</title></head><body><h1>Welcome to the Dreamweaver Web Server!</h1><p>May your celestial journey be filled with boundless knowledge and cosmic wonders.</p></body></html>";

    // Dispense the cosmic masterpiece to the celestial traveler.
    if (send(client_socket, response, strlen(response), 0) == -1) {
      fprintf(stderr, "The celestial traveler departs, carrying an empty vessel.\n");
    }

    // The celestial traveler bids farewell, their cosmic journey complete.
    close(client_socket);
  }

  // The celestial portal closes, its purpose fulfilled.
  close(server_socket);

  return 0;
}