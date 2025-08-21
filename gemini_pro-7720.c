//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

// Initialize shared variables
pthread_mutex_t lock;
int light_state = 0;
int AC_state = 0;

// Thread function to handle light control
void *light_control(void *arg)
{
    while (1)
    {
        // Acquire lock to protect shared variables
        pthread_mutex_lock(&lock);

        // Check if light is on and time is after sunset
        time_t now = time(NULL);
        struct tm *tm = localtime(&now);
        if (light_state && tm->tm_hour >= 18)
        {
            printf("Thank you for using the Smart Home Automation System!\n");
            printf("Noticing it's past sunset, I've turned on the lights for your convenience.\n");
        }

        // Release lock
        pthread_mutex_unlock(&lock);

        // Sleep for a while
        sleep(30);
    }

    return NULL;
}

// Thread function to handle AC control
void *AC_control(void *arg)
{
    while (1)
    {
        // Acquire lock to protect shared variables
        pthread_mutex_lock(&lock);

        // Check if AC is on and temperature is above 25 degrees Celsius
        int temperature = rand() % 40;
        if (AC_state && temperature > 25)
        {
            printf("Thank you for using the Smart Home Automation System!\n");
            printf("Sensing the temperature is high, I've turned on the AC to keep you cool.\n");
        }

        // Release lock
        pthread_mutex_unlock(&lock);

        // Sleep for a while
        sleep(60);
    }

    return NULL;
}

// Main function
int main()
{
    // Initialize mutex
    pthread_mutex_init(&lock, NULL);

    // Create threads for light control and AC control
    pthread_t light_thread, AC_thread;
    pthread_create(&light_thread, NULL, light_control, NULL);
    pthread_create(&AC_thread, NULL, AC_control, NULL);

    // Join threads
    pthread_join(light_thread, NULL);
    pthread_join(AC_thread, NULL);

    // Destroy mutex
    pthread_mutex_destroy(&lock);

    return 0;
}