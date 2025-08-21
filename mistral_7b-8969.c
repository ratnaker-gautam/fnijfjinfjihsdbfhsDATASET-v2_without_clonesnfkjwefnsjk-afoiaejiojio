//MISTRAL-7B DATASET v1.0 Category: Firewall ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <sys/socket.h>

#define PORT 8080
#define MAXLINE 80
#define BUFFER_SIZE 1024

// Romeo and Juliet inspired structures
typedef struct {
    char name[20];
    int port;
} House;

House Capulet = {"Capulet", 8000};
House Montague = {"Montague", 8001};

// Function to check if a packet belongs to a specific house
int check_house(char *packet, int length, House *house) {
    if (length < 20)
        return 0;

    for (int i = 0; i < strlen(house->name); i++) {
        if (packet[i] != house->name[i] && packet[i] != '_') {
            return 0;
        }
    }

    int house_port = *(int *) (packet + strlen(house->name));
    if (house_port != house->port)
        return 0;

    return 1;
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    // Initialize socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d\n", PORT);

    while (1) {
        // Accept new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address,
                                 (socklen_t *)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        char buffer[BUFFER_SIZE];
        int read_size;

        // Receive packet data from client
        read_size = recv(new_socket, buffer, BUFFER_SIZE, 0);
        if (read_size < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        // Check if packet belongs to Capulet or Montague
        if (check_house(buffer, read_size, &Capulet)) {
            printf("Packet from %s:%d accepted\n", Capulet.name, Capulet.port);
            send(new_socket, "Access granted\n", 13, 0);
        } else if (check_house(buffer, read_size, &Montague)) {
            printf("Packet from %s:%d accepted\n", Montague.name, Montague.port);
            send(new_socket, "Access granted\n", 13, 0);
        } else {
            printf("Unrecognized packet\n");
            send(new_socket, "Access denied\n", 12, 0);
        }

        close(new_socket);
    }

    return 0;
}