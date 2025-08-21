//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

struct contact {
  char name[50];
  char phone_number[20];
};

struct phone_book {
  int num_contacts;
  struct contact contacts[100];
};

int main() {
  int server_fd, new_socket, valread;
  struct sockaddr_in address;
  int addrlen = sizeof(address);
  char buffer[1024] = {0};
  
  // Creating a socket file descriptor
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }
  
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = htons(PORT);

  // Forcefully attaching socket to the port 8080
  if (bind(server_fd, (struct sockaddr *)&address, sizeof(address))<0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listening for incoming connections
  if (listen(server_fd, 3) < 0) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  struct phone_book phone_book;
  phone_book.num_contacts = 0;

  while (1) {
    // Waiting for a client to connect
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen))<0) {
      perror("accept");
      exit(EXIT_FAILURE);
    }
  
    // Receiving a message from the client
    valread = read(new_socket, buffer, 1024);
    if (valread < 0) {
      perror("read");
      exit(EXIT_FAILURE);
    }
    
    // Parsing the message
    char *command = strtok(buffer, " ");
    if (strcmp(command, "ADD") == 0) {
      char *name = strtok(NULL, " ");
      char *phone_number = strtok(NULL, " ");
      
      // Adding the contact to the phone book
      strcpy(phone_book.contacts[phone_book.num_contacts].name, name);
      strcpy(phone_book.contacts[phone_book.num_contacts].phone_number, phone_number);
      phone_book.num_contacts++;
      
      // Sending a confirmation message to the client
      char confirmation_message[1024] = "Contact added successfully";
      send(new_socket, confirmation_message, strlen(confirmation_message), 0);
    } else if (strcmp(command, "GET") == 0) {
      char *name = strtok(NULL, " ");
      
      // Searching for the contact in the phone book
      int i;
      for (i = 0; i < phone_book.num_contacts; i++) {
        if (strcmp(phone_book.contacts[i].name, name) == 0) {
          // Sending the contact's phone number to the client
          char phone_number_message[1024];
          sprintf(phone_number_message, "%s", phone_book.contacts[i].phone_number);
          send(new_socket, phone_number_message, strlen(phone_number_message), 0);
          break;
        }
      }
      
      // If the contact was not found
      if (i == phone_book.num_contacts) {
        char error_message[1024] = "Contact not found";
        send(new_socket, error_message, strlen(error_message), 0);
      }
    } else if (strcmp(command, "QUIT") == 0) {
      // Closing the connection with the client
      close(new_socket);
    }
  }
  
  // Closing the server socket
  close(server_fd);
  
  return 0;
}