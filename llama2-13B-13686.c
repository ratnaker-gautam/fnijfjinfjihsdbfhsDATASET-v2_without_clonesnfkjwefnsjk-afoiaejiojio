//LLAMA2-13B DATASET v1.0 Category: Unit converter ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_LENGTH 1024
#define PORT 8080

struct unit {
    char name[50];
    double factor;
};

struct unit units[] = {
    {"inch", 2.54},
    {"foot", 12},
    {"yard", 36},
    {"mile", 1760},
    {"pound", 0.453592},
    {"ounce", 0.0283495},
    {"gram", 0.001},
    {"kilogram", 1000},
    {"meter", 0.0254},
    {"centimeter", 0.01},
    {"mile/hour", 3600},
    {"meter/second", 3.6},
    {"kilo-", 1e3},
    {"micro-", 1e-6},
    {"macro-", 1e6},
};

int main(void) {
    int sock, client_sock;
    struct sockaddr_in server, client;
    char buffer[MAX_LENGTH];
    int n;

    // Create a listening socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        client_sock = accept(sock, (struct sockaddr *)&client, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        printf("Connection accepted from client...\n");

        // Read the request from the client
        n = read(client_sock, buffer, MAX_LENGTH);
        if (n < 0) {
            perror("read failed");
            exit(1);
        }

        // Parse the request
        char *ptr = buffer;
        char unit_name[50];
        double value;
        int i;
        for (i = 0; i < n; i++) {
            if (ptr[i] == ' ') {
                unit_name[i] = '\0';
                break;
            }
        }
        ptr += i;
        n = read(client_sock, &value, sizeof(double));
        if (n < 0) {
            perror("read failed");
            exit(1);
        }

        // Convert the value to the requested unit
        for (i = 0; i < sizeof(units) / sizeof(struct unit); i++) {
            if (strcmp(unit_name, units[i].name) == 0) {
                value *= units[i].factor;
                break;
            }
        }

        // Send the converted value back to the client
        char converted_value[50];
        sprintf(converted_value, "%.2f", value);
        write(client_sock, converted_value, strlen(converted_value));
        printf("Value converted to %s: %s\n", unit_name, converted_value);

        // Close the socket
        close(client_sock);
    }

    return 0;
}