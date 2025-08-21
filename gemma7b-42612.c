//Gemma-7B DATASET v1.0 Category: Chat server ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CLIENTS 10

typedef struct Client {
  char name[20];
  int socketfd;
  struct Client* next;
} Client;

Client* head = NULL;

void addClient(char* name, int socketfd) {
  Client* newClient = malloc(sizeof(Client));
  strcpy(newClient->name, name);
  newClient->socketfd = socketfd;
  newClient->next = NULL;

  if (head == NULL) {
    head = newClient;
  } else {
    Client* currentClient = head;
    while (currentClient->next) {
      currentClient = currentClient->next;
    }
    currentClient->next = newClient;
  }
}

void removeClient(char* name) {
  Client* currentClient = head;
  Client* previousClient = NULL;

  while (currentClient) {
    if (strcmp(currentClient->name, name) == 0) {
      if (previousClient) {
        previousClient->next = currentClient->next;
      } else {
        head = currentClient->next;
      }
      free(currentClient);
      return;
    }
    previousClient = currentClient;
    currentClient = currentClient->next;
  }

  printf("Client not found.\n");
}

int main() {
  // Create a socket and listen for clients
  // Add clients to the list
  // Remove clients from the list
  // Send and receive messages between clients

  return 0;
}