//Falcon2-11B DATASET v1.0 Category: Traffic Light Controller ; Style: multi-threaded
#include <stdio.h>
#include <pthread.h>

void* redLight(void* arg) {
    printf("Red light is on\n");
    sleep(5);
    printf("Green light is on\n");
    sleep(5);
    printf("Yellow light is on\n");
    sleep(5);
    printf("Red light is on\n");
    sleep(5);
    return NULL;
}

void* greenLight(void* arg) {
    printf("Green light is on\n");
    sleep(5);
    printf("Yellow light is on\n");
    sleep(5);
    printf("Green light is on\n");
    sleep(5);
    printf("Red light is on\n");
    sleep(5);
    return NULL;
}

void* yellowLight(void* arg) {
    printf("Yellow light is on\n");
    sleep(5);
    printf("Red light is on\n");
    sleep(5);
    printf("Green light is on\n");
    sleep(5);
    printf("Yellow light is on\n");
    sleep(5);
    printf("Red light is on\n");
    sleep(5);
    printf("Green light is on\n");
    sleep(5);
    printf("Yellow light is on\n");
    sleep(5);
    printf("Red light is on\n");
    sleep(5);
    return NULL;
}

int main() {
    pthread_t red, green, yellow;

    pthread_create(&red, NULL, redLight, NULL);
    pthread_create(&green, NULL, greenLight, NULL);
    pthread_create(&yellow, NULL, yellowLight, NULL);

    pthread_join(red, NULL);
    pthread_join(green, NULL);
    pthread_join(yellow, NULL);

    return 0;
}