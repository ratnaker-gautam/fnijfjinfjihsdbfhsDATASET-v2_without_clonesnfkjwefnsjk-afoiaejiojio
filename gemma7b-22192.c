//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: careful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SIZE 1024

typedef struct Sensor
{
    char sensor_name[MAX_SIZE];
    int sensor_id;
    int sensor_status;
} Sensor;

Sensor sensors[MAX_SIZE];

void update_sensor_status(int sensor_id, int status)
{
    for (int i = 0; i < MAX_SIZE; i++)
    {
        if (sensors[i].sensor_id == sensor_id)
        {
            sensors[i].sensor_status = status;
            break;
        }
    }
}

void check_intrusion(void)
{
    for (int i = 0; i < MAX_SIZE; i++)
    {
        if (sensors[i].sensor_status == 2)
        {
            printf("Intrusion detected at sensor %s!\n", sensors[i].sensor_name);
            system("alert.exe");
        }
    }
}

int main()
{
    // Initialize sensors
    for (int i = 0; i < MAX_SIZE; i++)
    {
        sensors[i].sensor_name[0] = '\0';
        sensors[i].sensor_id = -1;
        sensors[i].sensor_status = 0;
    }

    // Update sensor status
    update_sensor_status(1, 2);

    // Check for intrusion
    check_intrusion();

    return 0;
}