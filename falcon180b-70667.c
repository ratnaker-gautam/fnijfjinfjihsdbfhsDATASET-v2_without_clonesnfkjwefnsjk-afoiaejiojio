//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIGHTS 10
#define MAX_LIGHT_NAME_LEN 50
#define MAX_LIGHT_STATE_LEN 50

typedef struct {
    char name[MAX_LIGHT_NAME_LEN];
    char state[MAX_LIGHT_STATE_LEN];
} Light;

int main() {
    Light lights[MAX_LIGHTS];
    int num_lights = 0;
    char input[100];

    printf("Welcome to the Smart Home Light Control System\n");
    printf("=============================================\n");
    printf("Please enter the name of a light (or 'done' to finish):\n");
    while (fgets(input, sizeof(input), stdin)) {
        if (strcmp(input, "done") == 0) {
            break;
        }
        strcpy(lights[num_lights].name, input);
        printf("Please enter the current state of %s (on/off):\n", lights[num_lights].name);
        fgets(input, sizeof(input), stdin);
        strcpy(lights[num_lights].state, input);
        num_lights++;
    }

    printf("\n");
    printf("Current light settings:\n");
    printf("=======================\n");
    for (int i = 0; i < num_lights; i++) {
        printf("%s: %s\n", lights[i].name, lights[i].state);
    }

    printf("\n");
    printf("Enter the name of a light to change its state:\n");
    fgets(input, sizeof(input), stdin);
    for (int i = 0; i < num_lights; i++) {
        if (strcmp(lights[i].name, input) == 0) {
            printf("Please enter the new state for %s (on/off):\n", lights[i].name);
            fgets(input, sizeof(input), stdin);
            strcpy(lights[i].state, input);
            printf("%s state changed to %s.\n", lights[i].name, lights[i].state);
        }
    }

    return 0;
}