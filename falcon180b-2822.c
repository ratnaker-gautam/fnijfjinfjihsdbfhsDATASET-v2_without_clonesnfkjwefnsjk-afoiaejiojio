//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define TRUE   1
#define FALSE  0
#define DEBUG  TRUE

#define SERVER_IP   "127.0.0.1"
#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

#define LIGHT_ON  "light_on"
#define LIGHT_OFF "light_off"

int g_socket = 0;
char g_buffer[BUFFER_SIZE] = {0};

void *thread_func(void *arg)
{
    while (TRUE) {
        memset(g_buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(g_socket, g_buffer, BUFFER_SIZE, 0);

        if (bytes_received <= 0) {
            break;
        }

        char *command = strtok(g_buffer, "\r\n");
        if (command!= NULL) {
            printf("Received command: %s\n", command);

            if (strcmp(command, LIGHT_ON) == 0) {
                system("echo 1 > /sys/class/leds/led0/brightness");
            } else if (strcmp(command, LIGHT_OFF) == 0) {
                system("echo 0 > /sys/class/leds/led0/brightness");
            }
        }
    }

    return NULL;
}

int main()
{
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Socket creation failed\n");
        return -1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Connection failed\n");
        return -1;
    }

    g_socket = server_socket;

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, thread_func, NULL);

    while (TRUE) {
        char buffer[BUFFER_SIZE] = {0};
        fgets(buffer, BUFFER_SIZE, stdin);

        int bytes_sent = send(g_socket, buffer, strlen(buffer), 0);
        if (bytes_sent <= 0) {
            break;
        }
    }

    close(g_socket);
    return 0;
}