//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum light_state {
    RED,
    GREEN,
    YELLOW
};

struct light {
    enum light_state state;
    int duration;
};

struct intersection {
    struct light lights[4];
    int active_light;
};

void init_lights(struct light* lights, int num_lights) {
    for (int i = 0; i < num_lights; i++) {
        lights[i].state = RED;
        lights[i].duration = rand() % 10 + 1;
    }
}

void change_light(struct light* light) {
    switch (light->state) {
        case RED:
            light->state = GREEN;
            break;
        case GREEN:
            light->state = YELLOW;
            break;
        case YELLOW:
            light->state = RED;
            break;
    }
}

void update_lights(struct light* lights, int num_lights) {
    for (int i = 0; i < num_lights; i++) {
        lights[i].duration--;
        if (lights[i].duration <= 0) {
            change_light(&lights[i]);
            lights[i].duration = rand() % 10 + 1;
        }
    }
}

void print_lights(struct light* lights, int num_lights) {
    for (int i = 0; i < num_lights; i++) {
        printf("%s ", lights[i].state == RED? "R" :
                lights[i].state == GREEN? "G" : "Y");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    
    struct intersection intersection;
    intersection.active_light = 0;
    
    init_lights(intersection.lights, 4);
    
    while (1) {
        system("clear");
        print_lights(intersection.lights, 4);
        
        if (intersection.lights[intersection.active_light].state == RED) {
            printf("Waiting at red light...\n");
        } else {
            printf("Proceed with caution.\n");
        }
        
        update_lights(intersection.lights, 4);
        
        if (intersection.lights[intersection.active_light].state == GREEN) {
            intersection.active_light = (intersection.active_light + 1) % 4;
        }
        
        usleep(100000);
    }
    
    return 0;
}