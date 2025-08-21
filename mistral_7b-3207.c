//MISTRAL-7B DATASET v1.0 Category: Port Scanner ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <time.h>

// Define constants
#define PORT_MIN 1
#define PORT_MAX 65535
#define BUFFER_SIZE 1024
#define RITUAL_DURATION 10
#define RITUAL_DELAY 100
#define SIGNATURE "Secrets\n"

// Function prototypes
int connect_to_port(int port);
void print_result(int port, int status);

int main(int argc, char **argv) {
    int socket_desc, port_num;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];

    // Initialize the ritual
    printf("\n--- Ritual of the Port Seeker --- \n");
    srand(time(NULL));

    // Create a socket
    socket_desc = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_desc == -1) {
        perror("Could not create socket");
        exit(EXIT_FAILURE);
    }

    // Configure the address and port
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(0);

    // Bind the socket
    if (bind(socket_desc, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Could not bind socket");
        exit(EXIT_FAILURE);
    }

    // Start the ritual
    for (port_num = PORT_MIN; port_num <= PORT_MAX; port_num++) {
        // Prepare the offering
        char offering[strlen(argv[0]) + strlen(SIGNATURE) + 2];
        strcpy(offering, argv[0]);
        strcat(offering, SIGNATURE);

        // Send the offering to the port
        if (connect_to_port(port_num) == 1) {
            // Receive the response
            recv(socket_desc, buffer, BUFFER_SIZE, 0);

            // Interpret the response
            if (strstr(buffer, "open") != NULL) {
                print_result(port_num, 1);
            } else {
                print_result(port_num, 0);
            }

            // Close the connection
            close(socket_desc);

            // Prepare for the next offering
            sleep(RITUAL_DELAY);
        }

        // Move on to the next port
        sleep(RITUAL_DELAY);
    }

    // End the ritual
    printf("\n--- Ritual of the Port Seeker complete --- \n");
    close(socket_desc);
    exit(EXIT_SUCCESS);
}

int connect_to_port(int port) {
    int socket_desc, status;
    struct sockaddr_in server;

    // Connect to the port
    socket_desc = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_desc < 0) {
        perror("Could not connect to socket");
        return 0;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(port);

    if (inet_pton(AF_INET, "127.0.0.1", &server.sin_addr) <= 0) {
        perror("Invalid address / Address not supported");
        return 0;
    }

    if (connect(socket_desc, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection failed");
        status = 0;
    } else {
        status = 1;
    }

    return status;
}

void print_result(int port, int status) {
    if (status == 1) {
        printf("\nPort %d: OPEN\n", port);
    } else {
        printf("\nPort %d: CLOSED\n", port);
    }
}