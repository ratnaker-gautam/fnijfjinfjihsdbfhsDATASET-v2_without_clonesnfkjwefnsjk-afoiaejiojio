//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Function to add a product to the inventory
void add_product(int id, char* name, char* brand, int price, int quantity) {
    char message[100];
    sprintf(message, "%d %s %s %d %d", id, name, brand, price, quantity);
    send_message(message);
}

// Function to remove a product from the inventory
void remove_product(int id) {
    char message[100];
    sprintf(message, "%d", id);
    send_message(message);
}

// Function to display the inventory
void display_inventory() {
    char message[100];
    send_message(message);
}

// Function to connect to the server
int connect_to_server() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("ERROR opening socket\n");
        exit(1);
    }

    // Prepare the server's address struct
    portno = 12000; // Replace with the port number of the server
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        printf("ERROR connecting to server\n");
        exit(1);
    }

    return sockfd;
}

// Function to send a message to the server
void send_message(char* message) {
    int sockfd = connect_to_server();
    if (sockfd == -1) {
        printf("ERROR connecting to server\n");
        exit(1);
    }

    // Send the message to the server
    send(sockfd, message, strlen(message), 0);
}

// Function to receive a message from the server
void receive_message(char* message) {
    int sockfd = connect_to_server();
    if (sockfd == -1) {
        printf("ERROR connecting to server\n");
        exit(1);
    }

    // Receive the message from the server
    recv(sockfd, message, 100, 0);
}

// Function to handle different actions (such as adding, removing, or displaying products)
void handle_action(char* message) {
    char action[10];
    char product_id[10];
    char product_name[50];
    char product_brand[50];
    int product_price;
    int product_quantity;

    // Parse the message to get the action and product information
    sscanf(message, "%s %s %s %d %d", action, product_id, product_name, &product_price, &product_quantity);

    // Handle different actions
    if (strcmp(action, "add") == 0) {
        add_product(atoi(product_id), product_name, product_brand, product_price, product_quantity);
    } else if (strcmp(action, "remove") == 0) {
        remove_product(atoi(product_id));
    } else if (strcmp(action, "display") == 0) {
        display_inventory();
    }
}

// Main function
int main() {
    char message[100];
    int sockfd;

    // Connect to the server
    sockfd = connect_to_server();
    if (sockfd == -1) {
        printf("ERROR connecting to server\n");
        exit(1);
    }

    // Send initial message to connect
    sprintf(message, "connect");
    send_message(message);

    // Receive initial message from the server
    receive_message(message);

    // Loop to handle different actions
    while (1) {
        // Receive message from the server
        receive_message(message);

        // Handle the action
        handle_action(message);
    }

    return 0;
}