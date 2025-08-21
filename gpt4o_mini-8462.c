//GPT-4o-mini DATASET v1.0 Category: Smart home light control ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define ON 1
#define OFF 0

typedef struct {
    char *name;
    int state;
} Light;

void toggleLight(Light *light) {
    light->state = !light->state;
    if (light->state == ON) {
        printf("%s whispers to the darkness: 'Let there be light!'\n", light->name);
    } else {
        printf("%s embraces the shadows: 'I shall be unseen...'\n", light->name);
    }
}

void setColor(Light *light, char *color) {
    printf("As time weaves through the fabric of reality, %s dons a cloak of %s...\n", light->name, color);
}

void dimLight(Light *light, int level) {
    if (level < 0 || level > 100) {
        printf("The levels of obscurity can only stretch between 0 and 100!\n");
    } else {
        printf("%s dims its glow, embracing the twilight... %d%% brightness.\n", light->name, level);
    }
}

void interpretInput(char *input, Light *light) {
    if (strcmp(input, "toggle") == 0) {
        toggleLight(light);
    } else if (strncmp(input, "color ", 6) == 0) {
        setColor(light, input + 6);
    } else if (strncmp(input, "dim ", 4) == 0) {
        int level = atoi(input + 4);
        dimLight(light, level);
    } else {
        printf("The echoes of your command reverberate through the void...\n");
    }
}

void dream(int seconds) {
    printf("The universe pauses, as if holding its breath...\n");
    for (int i = 0; i < seconds; i++) {
        printf("A second in the cosmos... %d...\n", seconds - i);
        sleep(1);
    }
    printf("And then, a spark of existence returns.\n");
}

int main() {
    Light myLight = {"Celestial Glow", OFF};
    char input[50];

    printf("Welcome to the surreal control of *Celestial Glow*.\n");
    printf("Whisper to the light... (Type `toggle`, `color <color_name>`, `dim <level>`, or `exit`)\n");

    while (1) {
        printf("You: ");
        fgets(input, sizeof(input), stdin);

        if (strncmp(input, "exit", 4) == 0) {
            printf("The light bids you farewell as you step into the abyss.\n");
            break;
        }

        interpretInput(input, &myLight);
        dream(2);  // The universe needs time to process...
    }

    return 0;
}