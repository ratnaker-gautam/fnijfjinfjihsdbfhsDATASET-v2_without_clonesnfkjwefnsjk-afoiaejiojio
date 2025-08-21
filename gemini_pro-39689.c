//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 10
#define MAX_NAME_LENGTH 32
#define MAX_VALUE_LENGTH 128

typedef struct
{
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} device;

typedef struct
{
    device devices[MAX_DEVICES];
    int num_devices;
} home;

home create_home(void)
{
    home h;
    h.num_devices = 0;
    return h;
}

int add_device(home *h, char *name, char *value)
{
    if (h->num_devices >= MAX_DEVICES)
        return -1;

    strcpy(h->devices[h->num_devices].name, name);
    strcpy(h->devices[h->num_devices].value, value);
    h->num_devices++;

    return 0;
}

int get_device_value(home *h, char *name)
{
    for (int i = 0; i < h->num_devices; i++)
    {
        if (strcmp(h->devices[i].name, name) == 0)
        {
            return h->devices[i].value;
        }
    }

    return -1;
}

int set_device_value(home *h, char *name, char *value)
{
    for (int i = 0; i < h->num_devices; i++)
    {
        if (strcmp(h->devices[i].name, name) == 0)
        {
            strcpy(h->devices[i].value, value);
            return 0;
        }
    }

    return -1;
}

int main()
{
    home h = create_home();
    add_device(&h, "light", "off");
    add_device(&h, "temperature", "20.5");
    add_device(&h, "humidity", "50");

    printf("Light: %s\n", get_device_value(&h, "light"));
    printf("Temperature: %s\n", get_device_value(&h, "temperature"));
    printf("Humidity: %s\n", get_device_value(&h, "humidity"));

    set_device_value(&h, "light", "on");
    set_device_value(&h, "temperature", "21.0");

    printf("Light: %s\n", get_device_value(&h, "light"));
    printf("Temperature: %s\n", get_device_value(&h, "temperature"));
    printf("Humidity: %s\n", get_device_value(&h, "humidity"));

    return 0;
}