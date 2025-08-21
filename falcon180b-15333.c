//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define TRUE 1
#define FALSE 0
#define RED_LIGHT 0
#define YELLOW_LIGHT 1
#define GREEN_LIGHT 2
#define PEDESTRIAN_LIGHT 3
#define NUM_OF_LIGHTS 4

int light_states[NUM_OF_LIGHTS];
int current_light;
int duration[NUM_OF_LIGHTS];

void *change_light(void *arg) {
    int i;
    for(i = 0; i < NUM_OF_LIGHTS; i++) {
        if(light_states[i] == GREEN_LIGHT) {
            light_states[i] = YELLOW_LIGHT;
            duration[i] = rand() % 5 + 1;
        }
        else if(light_states[i] == YELLOW_LIGHT) {
            light_states[i] = RED_LIGHT;
            duration[i] = rand() % 10 + 1;
        }
        else if(light_states[i] == RED_LIGHT) {
            light_states[i] = GREEN_LIGHT;
            duration[i] = rand() % 15 + 1;
        }
        else if(light_states[i] == PEDESTRIAN_LIGHT) {
            light_states[i] = RED_LIGHT;
            duration[i] = rand() % 5 + 1;
        }
        usleep(duration[i] * 1000000);
    }
    return NULL;
}

int main() {
    int i, sock;
    struct sockaddr_in serv_addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if(sock < 0) {
        printf("Error opening socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8000);

    if(bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding to port 8000");
        exit(1);
    }

    if(listen(sock, 5) < 0) {
        printf("Error listening on port 8000");
        exit(1);
    }

    for(i = 0; i < NUM_OF_LIGHTS; i++) {
        light_states[i] = RED_LIGHT;
        duration[i] = rand() % 15 + 1;
    }

    while(TRUE) {
        int client_sock;
        struct sockaddr_in cli_addr;
        socklen_t cli_size;

        cli_size = sizeof(cli_addr);
        client_sock = accept(sock, (struct sockaddr *)&cli_addr, &cli_size);
        if(client_sock < 0) {
            printf("Error accepting connection");
            exit(1);
        }

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, change_light, NULL);

        close(client_sock);
    }

    return 0;
}