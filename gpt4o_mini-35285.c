//GPT-4o-mini DATASET v1.0 Category: Appointment Scheduler ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_APPOINTMENTS 10
#define BUFFER_SIZE 256

typedef struct {
    char name[100];
    char time[20];
} Appointment;

Appointment appointments[MAX_APPOINTMENTS];
int appointment_count = 0;
pthread_mutex_t appointment_mutex;

void *handle_client(void *new_socket) {
    int sock = *(int *)new_socket;
    char buffer[BUFFER_SIZE];

    while (1) {
        bzero(buffer, BUFFER_SIZE);
        int bytes_read = recv(sock, buffer, sizeof(buffer), 0);
        if (bytes_read <= 0) {
            close(sock);
            pthread_exit(NULL);
        }
        
        if (strcmp(buffer, "list") == 0) {
            pthread_mutex_lock(&appointment_mutex);
            send(sock, (char *)&appointments, sizeof(Appointment) * appointment_count, 0);
            pthread_mutex_unlock(&appointment_mutex);
        } else {
            Appointment new_appointment;
            sscanf(buffer, "%[^,],%s", new_appointment.name, new_appointment.time);
            pthread_mutex_lock(&appointment_mutex);
            if (appointment_count < MAX_APPOINTMENTS) {
                appointments[appointment_count++] = new_appointment;
                snprintf(buffer, sizeof(buffer), "Appointment for %s at %s added.", new_appointment.name, new_appointment.time);
            } else {
                snprintf(buffer, sizeof(buffer), "Appointment list full.");
            }
            pthread_mutex_unlock(&appointment_mutex);
            send(sock, buffer, strlen(buffer), 0);
        }
    }
}

int main() {
    pthread_mutex_init(&appointment_mutex, NULL);
    
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("Setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);
    
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept");
            exit(EXIT_FAILURE);
        }

        pthread_t tid;
        if (pthread_create(&tid, NULL, handle_client, (void *)&new_socket) < 0) {
            perror("Cannot create thread");
            exit(EXIT_FAILURE);
        }
    }

    close(server_fd);
    pthread_mutex_destroy(&appointment_mutex);
    return 0;
}