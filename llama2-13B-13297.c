//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define MAX_DB_SIZE 1000

// Structure to store client information
struct client {
    int sock;    // Socket for client connection
    char name[50]; // Name of the client
    int request; // Request made by the client (insert, delete, query)
    char query[100]; // Query made by the client
};

// Global variable to store the database
char db[MAX_DB_SIZE][50];

// Function to handle client connections
void handle_client(int sock) {
    char buff[100];
    struct client client;

    // Receive request from client
    recv(sock, buff, 100, 0);
    sscanf(buff, "%d %s %s", &client.request, client.name, client.query);

    // Process request
    if (client.request == 1) {
        // Insert request
        insert_record(client.name, client.query);
    } else if (client.request == 2) {
        // Delete request
        delete_record(client.name, client.query);
    } else if (client.request == 3) {
        // Query request
        query_record(client.name, client.query);
    }

    // Send response back to client
    send(sock, "OK", 3, 0);

    // Close socket
    close(sock);
}

// Function to insert a record into the database
void insert_record(char *name, char *query) {
    int i;

    // Check if the record already exists
    for (i = 0; i < MAX_DB_SIZE; i++) {
        if (strcmp(db[i], name) == 0) {
            // Record already exists, send error message
            send_error(name, "Record already exists");
            return;
        }
    }

    // Insert the record into the database
    strcpy(db[i], name);
    strcpy(db[i + 1], query);
    i++;

    // Send success message
    send_success(name, query);
}

// Function to delete a record from the database
void delete_record(char *name, char *query) {
    int i;

    // Check if the record exists
    for (i = 0; i < MAX_DB_SIZE; i++) {
        if (strcmp(db[i], name) == 0) {
            // Record exists, delete it
            memmove(db[i], db[i + 1], sizeof(db[i]));
            i--;
            break;
        }
    }

    // Send success message
    send_success(name, query);
}

// Function to query the database
void query_record(char *name, char *query) {
    int i;

    // Check if the record exists
    for (i = 0; i < MAX_DB_SIZE; i++) {
        if (strcmp(db[i], name) == 0) {
            // Record exists, send the query result
            send_query_result(name, query, db[i + 1]);
            break;
        }
    }
}

// Function to send error messages to clients
void send_error(char *name, char *message) {
    send(name, message, strlen(message), 0);
}

// Function to send success messages to clients
void send_success(char *name, char *message) {
    send(name, message, strlen(message), 0);
}

// Function to send query results to clients
void send_query_result(char *name, char *query, char *result) {
    send(name, result, strlen(result), 0);
}

int main() {
    int sock;
    struct sockaddr_in server_addr;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(sock, MAX_CLIENTS);

    while (1) {
        int client_sock;
        struct client client;

        // Accept incoming connection
        client_sock = accept(sock, NULL, NULL);
        recv(client_sock, client.name, 50, 0);
        recv(client_sock, client.query, 100, 0);

        // Handle client request
        handle_client(client_sock);

        // Close client socket
        close(client_sock);
    }

    return 0;
}