//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 12345
#define BACKLOG 5
#define NAME_LEN 50

// Structure to hold knight's information
typedef struct {
    char name[NAME_LEN];
    int strength;
} Knight;

// The Lord's castle, where we keep our holy grails of information
void error(const char *msg) {
    perror(msg);
    exit(1);
}

// Function to handle the request of knights
void knight_battle(int new_sock) {
    Knight challenger;
    char response[256];
    
    // Receiving knight information
    read(new_sock, &challenger, sizeof(Knight));
    printf("Knight %s approaches for battle with strength %d!\n", challenger.name, challenger.strength);
    
    // Simple logic to check battle outcome
    if(challenger.strength > 10) {
        sprintf(response, "Huzzah! The mighty %s wins the battle!\n", challenger.name);
    } else {
        sprintf(response, "Alas! The valiant %s has been vanquished...\n", challenger.name);
    }

    // Send the result back to the knight
    write(new_sock, response, sizeof(response));
    close(new_sock);
}

int main() {
    int sockfd, new_sock;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    
    // Setting up the lord's domain (server)
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error("Could not create socket!");

    // Declare the castle's structure
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);
    
    // Binding the socket to the lord's realm
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
        error("Binding failed!");

    listen(sockfd, BACKLOG);
    clilen = sizeof(cli_addr);
    
    printf("The castle's gates are open! Waiting for knights...\n");

    // Loop to accept multiple knights
    while (1) {
        new_sock = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (new_sock < 0) error("Knight's entrance denied!");

        // Call to arms for each knight
        knight_battle(new_sock);
    }

    close(sockfd);
    return 0;
}