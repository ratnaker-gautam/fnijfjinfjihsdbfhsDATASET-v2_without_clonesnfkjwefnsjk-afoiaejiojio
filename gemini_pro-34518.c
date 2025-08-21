//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, ret;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[256];

    // Initialize enigma messages
    char *secretMessage = "PXVHOXF SUHVHQW";
    char *morseMessage = "... --- ... -.- .-.. --";
    char *binaryMessage = "01010110 01100101 01110101 01110011 01110111 01100101";

    // Listen for clues
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Prepare for detective's arrival
    listen(sockfd, 5);

    // Greet the detective
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
        perror("Error accepting connection");
        exit(1);
    }

    // Send secret message in code
    ret = send(newsockfd, secretMessage, strlen(secretMessage), 0);
    if (ret < 0) {
        perror("Error sending secret message");
        exit(1);
    }

    // Dispatch morse message
    ret = send(newsockfd, morseMessage, strlen(morseMessage), 0);
    if (ret < 0) {
        perror("Error sending morse message");
        exit(1);
    }

    // Transmit binary message
    ret = send(newsockfd, binaryMessage, strlen(binaryMessage), 0);
    if (ret < 0) {
        perror("Error sending binary message");
        exit(1);
    }

    // Await detective's solution
    memset(buffer, 0, sizeof(buffer));
    ret = recv(newsockfd, buffer, sizeof(buffer), 0);
    if (ret < 0) {
        perror("Error receiving solution");
        exit(1);
    }

    // Decrypt detective's message
    char *solution = buffer;
    for (int i = 0; i < strlen(solution); i++) {
        switch (solution[i]) {
            case '0':
                solution[i] = '1';
                break;
            case '1':
                solution[i] = '0';
                break;
        }
    }

    // Validate detective's solution
    if (strcmp(solution, "SOLVED") == 0) {
        ret = send(newsockfd, "Congratulations!", strlen("Congratulations!"), 0);
        if (ret < 0) {
            perror("Error sending congratulations");
            exit(1);
        }
    } else {
        ret = send(newsockfd, "Try again!", strlen("Try again!"), 0);
        if (ret < 0) {
            perror("Error sending try again message");
            exit(1);
        }
    }

    // Close the case
    close(newsockfd);
    close(sockfd);

    return 0;
}