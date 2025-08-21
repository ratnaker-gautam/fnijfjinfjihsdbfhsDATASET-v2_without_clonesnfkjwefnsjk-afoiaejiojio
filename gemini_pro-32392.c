//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LIGHTS 16

typedef struct {
    char name[32];
    int state; // 0 = off, 1 = on
    int brightness; // 0-100%
    int color_temp; // 2700K-6500K
} light_t;

light_t lights[MAX_LIGHTS];
int num_lights = 0;

void init_lights() {
    for (int i = 0; i < MAX_LIGHTS; i++) {
        strcpy(lights[i].name, "Light");
        lights[i].state = 0;
        lights[i].brightness = 50;
        lights[i].color_temp = 4000;
    }
    num_lights = MAX_LIGHTS;
}

void list_lights() {
    printf("Lights:\n");
    for (int i = 0; i < num_lights; i++) {
        printf("%d. %s: %s, %d%%, %dK\n", i + 1, lights[i].name, lights[i].state ? "on" : "off", lights[i].brightness, lights[i].color_temp);
    }
}

void toggle_light(int light_num) {
    if (light_num < 1 || light_num > num_lights) {
        printf("Invalid light number\n");
        return;
    }
    lights[light_num - 1].state = !lights[light_num - 1].state;
    printf("Light %d is now %s\n", light_num, lights[light_num - 1].state ? "on" : "off");
}

void set_brightness(int light_num, int brightness) {
    if (light_num < 1 || light_num > num_lights) {
        printf("Invalid light number\n");
        return;
    }
    if (brightness < 0 || brightness > 100) {
        printf("Invalid brightness value\n");
        return;
    }
    lights[light_num - 1].brightness = brightness;
    printf("Light %d brightness set to %d%%\n", light_num, brightness);
}

void set_color_temp(int light_num, int color_temp) {
    if (light_num < 1 || light_num > num_lights) {
        printf("Invalid light number\n");
        return;
    }
    if (color_temp < 2700 || color_temp > 6500) {
        printf("Invalid color temperature value\n");
        return;
    }
    lights[light_num - 1].color_temp = color_temp;
    printf("Light %d color temperature set to %dK\n", light_num, color_temp);
}

void add_light(char *name) {
    if (num_lights >= MAX_LIGHTS) {
        printf("Maximum number of lights reached\n");
        return;
    }
    strcpy(lights[num_lights].name, name);
    lights[num_lights].state = 0;
    lights[num_lights].brightness = 50;
    lights[num_lights].color_temp = 4000;
    num_lights++;
    printf("Light '%s' added\n", name);
}

void remove_light(int light_num) {
    if (light_num < 1 || light_num > num_lights) {
        printf("Invalid light number\n");
        return;
    }
    for (int i = light_num - 1; i < num_lights - 1; i++) {
        strcpy(lights[i].name, lights[i + 1].name);
        lights[i].state = lights[i + 1].state;
        lights[i].brightness = lights[i + 1].brightness;
        lights[i].color_temp = lights[i + 1].color_temp;
    }
    num_lights--;
    printf("Light %d removed\n", light_num);
}

void save_lights() {
    FILE *fp = fopen("lights.txt", "w");
    if (fp == NULL) {
        printf("Error opening file\n");
        return;
    }
    for (int i = 0; i < num_lights; i++) {
        fprintf(fp, "%s,%d,%d,%d\n", lights[i].name, lights[i].state, lights[i].brightness, lights[i].color_temp);
    }
    fclose(fp);
    printf("Lights saved to file\n");
}

void load_lights() {
    FILE *fp = fopen("lights.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return;
    }
    char line[128];
    int i = 0;
    while (fgets(line, sizeof(line), fp)) {
        char *name = strtok(line, ",");
        int state = atoi(strtok(NULL, ","));
        int brightness = atoi(strtok(NULL, ","));
        int color_temp = atoi(strtok(NULL, ","));
        strcpy(lights[i].name, name);
        lights[i].state = state;
        lights[i].brightness = brightness;
        lights[i].color_temp = color_temp;
        i++;
    }
    fclose(fp);
    num_lights = i;
    printf("Lights loaded from file\n");
}

int main() {
    init_lights();
    list_lights();
    toggle_light(1);
    set_brightness(2, 75);
    set_color_temp(3, 5000);
    add_light("Living Room");
    remove_light(4);
    save_lights();
    load_lights();
    return 0;
}