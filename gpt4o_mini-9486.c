//GPT-4o-mini DATASET v1.0 Category: Appointment Scheduler ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX 100
#define BUFFER_SIZE 256

typedef struct {
    int id;
    char title[100];
    char datetime[100];
} Appointment;

Appointment appointments[MAX];
int appointment_count = 0;
pthread_mutex_t lock;

void *handle_client(void *socket_desc) {
    int sock = *(int *)socket_desc;
    char buffer[BUFFER_SIZE];
    int choice;

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        recv(sock, buffer, sizeof(buffer), 0);
        choice = atoi(buffer);

        if (choice == 1) { // Add appointment
            Appointment apt;
            recv(sock, &apt, sizeof(apt), 0);
            pthread_mutex_lock(&lock);
            appointments[appointment_count++] = apt;
            pthread_mutex_unlock(&lock);
            send(sock, "Appointment added", strlen("Appointment added"), 0);
        } else if (choice == 2) { // View appointments
            pthread_mutex_lock(&lock);
            for (int i = 0; i < appointment_count; i++) {
                send(sock, &appointments[i], sizeof(Appointment), 0);
            }
            pthread_mutex_unlock(&lock);
            send(sock, "END", strlen("END"), 0);
        } else if (choice == 3) { // Cancel appointment
            int id;
            recv(sock, &id, sizeof(id), 0);
            pthread_mutex_lock(&lock);
            for (int i = 0; i < appointment_count; i++) {
                if (appointments[i].id == id) {
                    appointments[i] = appointments[--appointment_count];
                    break;
                }
            }
            pthread_mutex_unlock(&lock);
            send(sock, "Appointment canceled", strlen("Appointment canceled"), 0);
        } else if (choice == 0) { // Exit
            break;
        } else {
            send(sock, "Invalid option", strlen("Invalid option"), 0);
        }
    }
    close(sock);
    return 0;
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    pthread_mutex_init(&lock, NULL);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }
    
    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen");
        exit(EXIT_FAILURE);
    }

    printf("Appointment Scheduler Server started on port %d\n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
            perror("Accept");
            exit(EXIT_FAILURE);
        }

        printf("New connection established.\n");
        pthread_t client_thread;
        if (pthread_create(&client_thread, NULL, handle_client, (void *)&new_socket) < 0) {
            perror("Thread creation failed");
            exit(EXIT_FAILURE);
        }
        pthread_detach(client_thread);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}