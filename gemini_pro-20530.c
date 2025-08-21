//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

// Define the intrusion detection system's configuration
#define IDS_PORT 8080
#define IDS_IP_ADDRESS "127.0.0.1"
#define IDS_NUM_THREADS 4

// Define the intrusion detection system's data structures
typedef struct {
    char *ip_address;
    int port;
    time_t timestamp;
    char *signature;
} intrusion_event;

typedef struct {
    pthread_t thread;
    int socket_fd;
} ids_thread;

// Define the intrusion detection system's functions
void *ids_thread_main(void *arg);
void ids_handle_connection(int socket_fd);
void ids_log_event(intrusion_event *event);

// Main function
int main(int argc, char *argv[]) {
    // Create the intrusion detection system's socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("socket");
        exit(1);
    }

    // Bind the intrusion detection system's socket to the IDS_IP_ADDRESS and IDS_PORT
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(IDS_PORT);
    server_addr.sin_addr.s_addr = inet_addr(IDS_IP_ADDRESS);
    if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections on the intrusion detection system's socket
    if (listen(socket_fd, 10) == -1) {
        perror("listen");
        exit(1);
    }

    // Create the intrusion detection system's threads
    ids_thread threads[IDS_NUM_THREADS];
    for (int i = 0; i < IDS_NUM_THREADS; i++) {
        threads[i].socket_fd = -1;
        if (pthread_create(&threads[i].thread, NULL, ids_thread_main, &threads[i]) != 0) {
            perror("pthread_create");
            exit(1);
        }
    }

    // Accept incoming connections on the intrusion detection system's socket
    while (1) {
        // Accept an incoming connection
        int client_socket_fd = accept(socket_fd, NULL, NULL);
        if (client_socket_fd == -1) {
            perror("accept");
            continue;
        }

        // Find an available thread to handle the connection
        int thread_index = -1;
        for (int i = 0; i < IDS_NUM_THREADS; i++) {
            if (threads[i].socket_fd == -1) {
                thread_index = i;
                break;
            }
        }

        // If no threads are available, drop the connection
        if (thread_index == -1) {
            close(client_socket_fd);
            continue;
        }

        // Assign the connection to the thread
        threads[thread_index].socket_fd = client_socket_fd;
    }

    // Close the intrusion detection system's socket
    close(socket_fd);

    // Exit the program
    return 0;
}

// Thread main function
void *ids_thread_main(void *arg) {
    ids_thread *thread = (ids_thread *)arg;

    // Run the thread until it is terminated
    while (1) {
        // If the thread has a connection, handle it
        if (thread->socket_fd != -1) {
            ids_handle_connection(thread->socket_fd);
            close(thread->socket_fd);
            thread->socket_fd = -1;
        }

        // Sleep for a short period of time to avoid busy waiting
        sleep(1);
    }

    return NULL;
}

// Handle an incoming connection
void ids_handle_connection(int socket_fd) {
    // Receive the intrusion event from the client
    intrusion_event event;
    if (recv(socket_fd, &event, sizeof(event), 0) == -1) {
        perror("recv");
        return;
    }

    // Log the intrusion event
    ids_log_event(&event);
}

// Log an intrusion event
void ids_log_event(intrusion_event *event) {
    // Open the intrusion detection system's log file
    FILE *log_file = fopen("ids.log", "a");
    if (log_file == NULL) {
        perror("fopen");
        return;
    }

    // Write the intrusion event to the log file
    fprintf(log_file, "%s %d %ld %s\n", event->ip_address, event->port, event->timestamp, event->signature);

    // Close the intrusion detection system's log file
    fclose(log_file);
}