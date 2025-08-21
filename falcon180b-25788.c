//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define GPS_LOCATION_UPDATE_INTERVAL 5000 // 5 seconds

typedef struct {
    double latitude;
    double longitude;
} GPSLocation;

GPSLocation currentLocation = {0, 0};

void *gps_thread(void *arg) {
    while (1) {
        usleep(GPS_LOCATION_UPDATE_INTERVAL * 1000);
        currentLocation.latitude += 0.0001;
        currentLocation.longitude += 0.0001;
        printf("GPS Location updated: %lf, %lf\n", currentLocation.latitude, currentLocation.longitude);
    }
    return NULL;
}

int main() {
    int server_socket;
    struct sockaddr_in server_addr;
    int client_socket;
    struct sockaddr_in client_addr;
    socklen_t client_size;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, 5) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        client_size = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_size);

        if (client_socket < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }

        pthread_t gps_thread_id;
        pthread_create(&gps_thread_id, NULL, gps_thread, NULL);

        char buffer[BUFFER_SIZE];
        memset(buffer, 0, BUFFER_SIZE);

        sprintf(buffer, "GPS Location: %lf, %lf\n", currentLocation.latitude, currentLocation.longitude);

        send(client_socket, buffer, strlen(buffer), 0);
        close(client_socket);
    }

    close(server_socket);
    return 0;
}