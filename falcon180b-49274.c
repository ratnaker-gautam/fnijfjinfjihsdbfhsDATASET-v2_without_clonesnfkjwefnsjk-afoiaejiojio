//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_LIGHTS 4
#define MAX_LIGHT_NAME_LEN 20
#define MAX_LIGHT_STATE_LEN 50
#define MAX_LIGHT_SCHEDULE_LEN 100

typedef struct {
    char name[MAX_LIGHT_NAME_LEN];
    char state[MAX_LIGHT_STATE_LEN];
    char schedule[MAX_LIGHT_SCHEDULE_LEN];
} Light;

void print_light(Light light) {
    printf("Name: %s\n", light.name);
    printf("State: %s\n", light.state);
    printf("Schedule: %s\n", light.schedule);
}

void set_light_name(Light *light, char *name) {
    strcpy(light->name, name);
}

void set_light_state(Light *light, char *state) {
    strcpy(light->state, state);
}

void set_light_schedule(Light *light, char *schedule) {
    strcpy(light->schedule, schedule);
}

int get_current_time() {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    int hour = t->tm_hour;
    int minute = t->tm_min;
    return hour * 60 + minute;
}

int compare_times(char *time1, char *time2) {
    int hour1, minute1, hour2, minute2;
    sscanf(time1, "%d:%d", &hour1, &minute1);
    sscanf(time2, "%d:%d", &hour2, &minute2);
    return (hour1 * 60 + minute1) - (hour2 * 60 + minute2);
}

void turn_light_on(Light *light) {
    printf("Turning light %s on\n", light->name);
}

void turn_light_off(Light *light) {
    printf("Turning light %s off\n", light->name);
}

void update_light_state(Light *light, int current_time) {
    if (strcmp(light->state, "on") == 0) {
        if (strcmp(light->schedule, "")!= 0) {
            char *token = strtok(light->schedule, ",");
            while (token!= NULL) {
                int schedule_time = atoi(token);
                if (schedule_time == current_time) {
                    turn_light_off(light);
                }
                token = strtok(NULL, ",");
            }
        }
    } else if (strcmp(light->state, "off") == 0) {
        if (strcmp(light->schedule, "")!= 0) {
            char *token = strtok(light->schedule, ",");
            while (token!= NULL) {
                int schedule_time = atoi(token);
                if (schedule_time == current_time) {
                    turn_light_on(light);
                }
                token = strtok(NULL, ",");
            }
        }
    }
}

int main() {
    Light lights[NUM_LIGHTS];
    for (int i = 0; i < NUM_LIGHTS; i++) {
        sprintf(lights[i].name, "Light %d", i + 1);
        set_light_state(&lights[i], "off");
        set_light_schedule(&lights[i], "");
    }

    while (1) {
        for (int i = 0; i < NUM_LIGHTS; i++) {
            update_light_state(&lights[i], get_current_time());
        }
        sleep(1);
    }

    return 0;
}