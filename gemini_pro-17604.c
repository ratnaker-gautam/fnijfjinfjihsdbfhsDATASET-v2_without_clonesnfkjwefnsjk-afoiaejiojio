//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <pthread.h>

#define RED     1
#define YELLOW  2
#define GREEN   3
#define OFF     0
#define DURATION 3

static int current_light = RED;
static int next_light = YELLOW;
static int duration = DURATION;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

static void *traffic_light_controller(void *arg)
{
    while (1) {
        pthread_mutex_lock(&mutex);

        if (duration == 0) {
            current_light = next_light;
            switch (current_light) {
                case RED:
                    next_light = YELLOW;
                    break;
                case YELLOW:
                    next_light = GREEN;
                    break;
                case GREEN:
                    next_light = RED;
                    break;
                default:
                    break;
            }
            duration = DURATION;
        } else {
            duration--;
        }

        pthread_mutex_unlock(&mutex);

        sleep(1);
    }

    return NULL;
}

int main(int argc, char **argv)
{
    pthread_t tid;

    pthread_create(&tid, NULL, traffic_light_controller, NULL);

    while (1) {
        pthread_mutex_lock(&mutex);

        switch (current_light) {
            case RED:
                printf("RED\n");
                break;
            case YELLOW:
                printf("YELLOW\n");
                break;
            case GREEN:
                printf("GREEN\n");
                break;
            default:
                break;
        }

        pthread_mutex_unlock(&mutex);

        sleep(1);
    }

    return 0;
}