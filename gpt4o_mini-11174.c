//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

void investigate_case(int client_socket, const char *case_number) {
    // Simulating a case investigation.
    // In a real application, this data might be fetched from a database.
    if (strcmp(case_number, "221B") == 0) {
        send(client_socket, "The case of the Hound of the Baskervilles.\nClue: A mysterious footprints were found near the moors.\n", BUFFER_SIZE, 0);
    } else if (strcmp(case_number, "MORIARTY") == 0) {
        send(client_socket, "Professor James Moriarty - criminal mastermind.\nClue: He leaves behind a white rose at every crime scene.\n", BUFFER_SIZE, 0);
    } else if (strcmp(case_number, "DANCING_MEN") == 0) {
        send(client_socket, "The Dancing Men: A mysterious code.\nClue: Look for the secret message hidden in the figures.\n", BUFFER_SIZE, 0);
    } else {
        send(client_socket, "Unknown case. Please provide a valid case number.\n", BUFFER_SIZE, 0);
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Prevent "Address already in use" error
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Any address
    address.sin_port = htons(PORT); // Port

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for clients
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen");
        exit(EXIT_FAILURE);
    }

    printf("Sherlock Holmes Investigation Agency is now open. Listening on port %d...\n", PORT);

    while (1) {
        // Accept new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept");
            exit(EXIT_FAILURE);
        }

        // Receiving case number from the detective
        int valread = read(new_socket, buffer, BUFFER_SIZE);
        buffer[valread] = '\0'; // Null-terminate the string

        printf("Detective's inquiry received: %s\n", buffer);
        
        // Investigate the case
        investigate_case(new_socket, buffer);

        // Close the socket for the current connection
        close(new_socket);
        memset(buffer, 0, sizeof(buffer)); // Clear the buffer
    }

    close(server_fd);
    return 0;
}