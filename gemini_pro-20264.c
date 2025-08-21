//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <signal.h>
#include <string.h>
#include <time.h>

#define TEMPERATURE_FILE "/sys/class/thermal/thermal_zone0/temp"

double get_temperature()
{
    FILE *file = fopen(TEMPERATURE_FILE, "r");
    if (!file)
    {
        return -1;
    }

    char *line = NULL;
    size_t len = 0;
    getline(&line, &len, file);
    fclose(file);

    return atof(line) / 1000.0;
}

bool is_temperature_above_threshold(double temperature, double threshold)
{
    return temperature > threshold;
}

void send_email(char *message)
{
    // Send an email using your preferred method.
}

void handle_temperature_change(int signum)
{
    double temperature = get_temperature();

    if (is_temperature_above_threshold(temperature, 80.0))
    {
        char message[100];
        sprintf(message, "Temperature is too high: %.2f", temperature);
        send_email(message);
    }
}

int main()
{
    signal(SIGALRM, handle_temperature_change);
    alarm(1);

    while (true)
    {
        sleep(1);
    }

    return 0;
}