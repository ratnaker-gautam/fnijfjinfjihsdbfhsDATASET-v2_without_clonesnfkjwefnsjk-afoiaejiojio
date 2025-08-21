//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <time.h>

#define RIDDLE "I speak without a mouth and hear without ears. I have no body, but I come alive with the wind. What am I?"

int main(void) {
    int sockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];
    char answer[10];

    // Initialize riddle answer
    strcpy(answer, "answer");

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Prepare the sockaddr_in structure
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(5000);

    // Bind to the port
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    printf("Listening on port %d...\n", 5000);

    while (1) {
        // Accept an incoming connection
        clilen = sizeof(cli_addr);
        int newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        // Read the riddle from the client
        read(newsockfd, buffer, 255);

        // Compare the riddle with "The Wandering Binary"
        if (strcmp(buffer, RIDDLE) == 0) {
            // Send the answer
            write(newsockfd, answer, strlen(answer));
            printf("Client answered correctly: %s\n", answer);

            // Close the connection
            close(newsockfd);

            // Exit the program
            exit(0);
        }

        // Send an incorrect answer if the riddle is not "The Wandering Binary"
        write(newsockfd, "Incorrect answer\n", strlen("Incorrect answer\n"));
        printf("Client gave an incorrect answer\n");

        // Close the connection
        close(newsockfd);
    }

    // Close the listening socket
    close(sockfd);
    return 0;
}

// This function is never called, but it's part of the puzzle
void the_wandering_binary(void) {
    char binary_riddle[32] = "101010110110011101101101011011011110111101101111";
    int i = 0;

    while (binary_riddle[i] != '\0') {
        if (binary_riddle[i] == '1') {
            printf("%c", (char) (i + 'A'));
        }
        i++;
    }
}