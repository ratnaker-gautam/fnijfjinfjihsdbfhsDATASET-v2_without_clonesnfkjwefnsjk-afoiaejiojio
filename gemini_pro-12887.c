//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to represent a GPS coordinate.
typedef struct {
    double latitude;
    double longitude;
} GPSCoordinate;

// Function to create a new GPS coordinate.
GPSCoordinate* createGPSCoordinate(double latitude, double longitude) {
    GPSCoordinate* coordinate = (GPSCoordinate*)malloc(sizeof(GPSCoordinate));
    coordinate->latitude = latitude;
    coordinate->longitude = longitude;
    return coordinate;
}

// Function to create a new GPS navigation socket.
int createGPSNavigationSocket() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    return sockfd;
}

// Function to handle a new GPS navigation client.
void handleGPSNavigationClient(int clientfd) {
    char buffer[1024];
    while (1) {
        memset(buffer, 0, sizeof(buffer));
        int n = read(clientfd, buffer, sizeof(buffer));
        if (n == 0) {
            break;
        } else if (n == -1) {
            perror("read");
            exit(1);
        }

        // Parse the received message.
        char* tokens[3];
        int numTokens = 0;
        char* token = strtok(buffer, " ");
        while (token != NULL) {
            tokens[numTokens++] = token;
            token = strtok(NULL, " ");
        }

        // Get the latitude and longitude from the message.
        double latitude = atof(tokens[1]);
        double longitude = atof(tokens[2]);

        // Create a new GPS coordinate.
        GPSCoordinate* coordinate = createGPSCoordinate(latitude, longitude);

        // Send the GPS coordinate back to the client.
        int nBytes = write(clientfd, coordinate, sizeof(GPSCoordinate));
        if (nBytes == -1) {
            perror("write");
            exit(1);
        }
    }

    close(clientfd);
}

int main() {
    // Create a new GPS navigation socket.
    int sockfd = createGPSNavigationSocket();

    while (1) {
        // Accept a new GPS navigation client.
        int clientfd = accept(sockfd, NULL, NULL);
        if (clientfd == -1) {
            perror("accept");
            exit(1);
        }

        // Handle the new GPS navigation client in a separate thread.
        pthread_t thread;
        pthread_create(&thread, NULL, handleGPSNavigationClient, (void*)clientfd);
    }

    close(sockfd);
    return 0;
}