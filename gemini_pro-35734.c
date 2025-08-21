//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: shocked
// **Behold, the Shocking Socket!**

#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
#define PORT 8080

int main() {
    // **Step 1: Create Socket**
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed... GASP!");
        exit(EXIT_FAILURE);
    }
    printf("Socket created! Prepare to be amazed...\n");

    // **Step 2: Assign Address**
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // **Step 3: Bind Socket**
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("Socket binding failed... Aaaagghh!");
        exit(EXIT_FAILURE);
    }
    printf("Socket bound! Zap! Pow! Bang!\n");

    // **Step 4: Listen for Connections**
    if (listen(sockfd, 5) < 0) {
        perror("Listen failed... Bolts from the blue!");
        exit(EXIT_FAILURE);
    }
    printf("Listening for connections... Electrostatic sparks will fly!\n");

    // **Step 5: Accept Connection**
    struct sockaddr_in client_addr;
    int client_len = sizeof(client_addr);
    int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (client_sockfd < 0) {
        perror("Accept failed... Fireworks turned into fizzle!");
        exit(EXIT_FAILURE);
    }
    printf("Connection accepted! Sparkles and thunder!\n");

    // **Step 6: Receive Data**
    char buffer[1024];
    int n = recv(client_sockfd, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("Receive failed... Cosmic rays scrambled the signal!");
        exit(EXIT_FAILURE);
    }
    printf("Data received! Electricity flows through the wire.\n\n%s\n", buffer);

    // **Step 7: Send Data**
    char *response = "Hello from the server! We're charged up and ready to go!";
    n = send(client_sockfd, response, strlen(response), 0);
    if (n < 0) {
        perror("Send failed... Power surge took the cables down!");
        exit(EXIT_FAILURE);
    }
    printf("Data sent! Bolts of brilliance illuminate the network.\n");

    // **Step 8: Close Connections**
    close(client_sockfd);
    close(sockfd);
    printf("Connections closed! The current has stopped flowing.\n");

    return 0;
}