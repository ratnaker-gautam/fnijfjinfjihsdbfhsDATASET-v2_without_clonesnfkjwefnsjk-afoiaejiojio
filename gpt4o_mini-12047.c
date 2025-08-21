//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOVERS 2
#define MAX_SCENES 10

typedef struct {
    char name[30];
    int fate; // 0 for alive, 1 for dead
} Lover;

typedef struct {
    int scene_id;
    char description[100];
    int impact_level; // Reflects how the scene affects the lovers
} Scene;

void initialize_lovers(Lover *lovers) {
    strcpy(lovers[0].name, "Romeo");
    lovers[0].fate = 0; // Alive
    strcpy(lovers[1].name, "Juliet");
    lovers[1].fate = 0; // Alive
}

void initialize_scenes(Scene *scenes) {
    scenes[0] = (Scene){1, "Romeo meets Juliet at the ball.", 2};
    scenes[1] = (Scene){2, "Romeo secretly marries Juliet.", 3};
    scenes[2] = (Scene){3, "Tybalt challenges Romeo.", 1};
    scenes[3] = (Scene){4, "Juliet is told she must marry Paris.", 2};
    scenes[4] = (Scene){5, "Romeo kills Tybalt in a duel.", 4};
    scenes[5] = (Scene){6, "Romeo is banished from Verona.", 3};
    scenes[6] = (Scene){7, "Juliet takes a potion to feign death.", 5};
    scenes[7] = (Scene){8, "Romeo finds Juliet and believes she is dead.", 5};
    scenes[8] = (Scene){9, "Romeo drinks poison.", 5};
    scenes[9] = (Scene){10, "Juliet awakens and sees Romeo dead.", 5};
}

void print_scene(Scene scene) {
    printf("Scene %d: %s\n", scene.scene_id, scene.description);
}

void process_scene(Lover *lovers, Scene scene) {
    print_scene(scene);
    if (scene.impact_level > 4) {
        for (int i = 0; i < MAX_LOVERS; i++) {
            lovers[i].fate = 1; // Both lovers meet their tragic end
        }
    } else if (scene.impact_level > 2) {
        lovers[1].fate = 1; // We assume Juliet dies
    }
}

void show_fate(Lover *lovers) {
    for (int i = 0; i < MAX_LOVERS; i++) {
        printf("%s is %s\n", lovers[i].name, lovers[i].fate == 0 ? "alive" : "dead");
    }
}

int main() {
    Lover lovers[MAX_LOVERS];
    Scene scenes[MAX_SCENES];

    initialize_lovers(lovers);
    initialize_scenes(scenes);

    for (int i = 0; i < MAX_SCENES; i++) {
        process_scene(lovers, scenes[i]);
        show_fate(lovers);
        printf("\n");
        // Introduce a pause for dramatic effect
        system("sleep 1");
    }

    printf("The tragic tale of Romeo and Juliet unfolds as fate intertwines.\n");
    return 0;
}