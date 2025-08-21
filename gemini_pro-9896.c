//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: creative
// Welcome to the Enchanted Forest! Where secrets whisper and pixels dance.

#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

// Our magical spellbook for network wizardry
int server_socket;
int client_socket;
struct sockaddr_in server_address, client_address;
socklen_t client_address_len;

// The Enchanted Forest, where secrets bloom
char *secret_forest = "The trees whisper secrets, the flowers dance in the breeze, and the moonlight paints a magical tapestry.";

// Time traveler's hourglass
int main() {
  // Casting the spell to summon the server
  server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("Socket summoning failed! The enchantment is amiss.");
    return -1;
  }

  // Setting the coordinates for our server's ethereal realm
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(54321); // Port 54321: The Gateway to Wonder
  server_address.sin_addr.s_addr = INADDR_ANY;

  // Binding the server to the enchanted realm
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
    perror("Binding failed! The realm is closed to visitors.");
    return -1;
  }

  // Listening for adventurers seeking the secret
  if (listen(server_socket, 10) == -1) {
    perror("Listening failed! The forest is silent.");
    return -1;
  }

  // Time to welcome explorers to our enchanted realm
  while (1) {
    client_address_len = sizeof(client_address);
    client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_len);
    if (client_socket == -1) {
      perror("Connection failed! The adventurer got lost in the ethereal realm.");
      continue;
    }

    // Generating a random time seed to keep the secret ever-changing
    srand(time(NULL));
    int secret_index = rand() % strlen(secret_forest);

    // Unveiling the secrets of the Enchanted Forest
    send(client_socket, secret_forest + secret_index, strlen(secret_forest + secret_index), 0);
    printf("Revealing the secrets: '%s'\n", secret_forest + secret_index);

    // Saying farewell to our intrepid traveler
    close(client_socket);
  }

  // Closing the gateway to the Enchanted Forest
  close(server_socket);
  return 0;
}