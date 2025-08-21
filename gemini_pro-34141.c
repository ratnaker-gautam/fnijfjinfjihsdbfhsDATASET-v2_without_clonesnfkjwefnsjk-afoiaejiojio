//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: ultraprecise
#include <stdint.h>
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define PORT 5555
#define BUFFER_SIZE 1024

// Function to parse the input command and extract the desired thrust values.
void parse_command(char *command, uint8_t *front_left, uint8_t *front_right, uint8_t *back_left, uint8_t *back_right) {
    char *token = strtok(command, " ");
    if (token != NULL) {
        *front_left = atoi(token);
        token = strtok(NULL, " ");
        if (token != NULL) {
            *front_right = atoi(token);
            token = strtok(NULL, " ");
            if (token != NULL) {
                *back_left = atoi(token);
                token = strtok(NULL, " ");
                if (token != NULL) {
                    *back_right = atoi(token);
                }
            }
        }
    }
}

// Function to send the thrust values to the drone.
void send_thrust(uint8_t front_left, uint8_t front_right, uint8_t back_left, uint8_t back_right) {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    char buffer[BUFFER_SIZE];
    sprintf(buffer, "%u %u %u %u", front_left, front_right, back_left, back_right);

    int len = sendto(sock, buffer, strlen(buffer), 0, (struct sockaddr *) &addr, sizeof(addr));
    if (len < 0) {
        perror("sendto");
        exit(1);
    }

    close(sock);
}

// Main function
int main() {
    // Create a socket for communication with the drone.
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to the specified port.
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sock, (struct sockaddr *) &addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Continuously listen for input commands and send the corresponding thrust values to the drone.
    while (1) {
        char buffer[BUFFER_SIZE];
        int len = recvfrom(sock, buffer, BUFFER_SIZE, 0, NULL, NULL);
        if (len < 0) {
            perror("recvfrom");
            exit(1);
        }

        // Parse the input command and extract the desired thrust values.
        uint8_t front_left, front_right, back_left, back_right;
        parse_command(buffer, &front_left, &front_right, &back_left, &back_right);

        // Send the thrust values to the drone.
        send_thrust(front_left, front_right, back_left, back_right);
    }

    // Close the socket.
    close(sock);

    return 0;
}