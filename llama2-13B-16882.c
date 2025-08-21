//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_OBJECTS 10
#define MAX_SPEECH 50

typedef struct object {
    char name[50];
    char speech[MAX_SPEECH];
    int x;
    int y;
} object;

typedef struct world {
    object objects[MAX_OBJECTS];
    int num_objects;
} world;

void init_world(world *w) {
    int i;
    for (i = 0; i < MAX_OBJECTS; i++) {
        w->objects[i].name[0] = '\0';
        w->objects[i].speech[0] = '\0';
        w->objects[i].x = 0;
        w->objects[i].y = 0;
    }
    w->num_objects = 0;
}

void add_object(world *w, char *name, int x, int y) {
    object *obj = (object *) malloc(sizeof(object));
    strcpy(obj->name, name);
    obj->x = x;
    obj->y = y;
    w->objects[w->num_objects] = *obj;
    w->num_objects++;
}

void speak(world *w, int obj_id, char *speech) {
    object *obj = &w->objects[obj_id];
    strcat(obj->speech, speech);
}

void move(world *w, int obj_id, int x, int y) {
    object *obj = &w->objects[obj_id];
    obj->x = x;
    obj->y = y;
}

void print_world(world *w) {
    int i;
    for (i = 0; i < w->num_objects; i++) {
        printf("Object %d: %s at (%d, %d)\n", i, w->objects[i].name, w->objects[i].x, w->objects[i].y);
    }
}

int main() {
    srand(time(NULL));
    world w;
    init_world(&w);

    add_object(&w, "Alice", 10, 10);
    add_object(&w, "Bob", 20, 20);
    add_object(&w, "Charlie", 30, 30);

    speak(&w, 0, "Hello, world!");
    speak(&w, 1, "I'm so bored.");
    speak(&w, 2, "Let's go on an adventure!");

    move(&w, 0, 20, 30);
    move(&w, 1, 40, 40);
    move(&w, 2, 50, 50);

    print_world(&w);

    return 0;
}