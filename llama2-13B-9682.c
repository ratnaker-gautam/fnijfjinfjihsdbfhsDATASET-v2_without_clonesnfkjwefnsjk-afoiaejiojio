//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_OBJS 1000
#define MAX_NAMELEN 256

typedef struct {
    char name[MAX_NAMELEN];
    double ra;
    double dec;
    double distance;
} obj_t;

// Function prototypes
void init_database(void);
void add_object(obj_t *obj);
void query_objects(double distance, char *name);
void print_objects(void);

// Global variables
obj_t objects[MAX_OBJS];
int num_objects = 0;

// Function implementations

void init_database(void) {
    int i;
    for (i = 0; i < MAX_OBJS; i++) {
        objects[i].name[0] = '\0';
        objects[i].ra = (double)rand() / RAND_MAX * 360.0 - 180.0;
        objects[i].dec = (double)rand() / RAND_MAX * 180.0 - 90.0;
        objects[i].distance = (double)rand() / RAND_MAX * 1000.0;
    }
    num_objects = i;
}

void add_object(obj_t *obj) {
    int i;
    for (i = 0; i < num_objects; i++) {
        if (strcmp(objects[i].name, obj->name) == 0) {
            // Object already exists, update its distance
            objects[i].distance = obj->distance;
            break;
        }
    }
    if (i == num_objects) {
        // Object does not exist, add it to the end
        memcpy(&objects[num_objects], obj, sizeof(obj_t));
        num_objects++;
    }
}

void query_objects(double distance, char *name) {
    int i;
    for (i = 0; i < num_objects; i++) {
        if (distance == 0.0 || objects[i].distance <= distance) {
            if (strcmp(name, objects[i].name) == 0) {
                printf("Object found: %s (%f, %f km)\n", objects[i].name, objects[i].ra, objects[i].dec);
            }
        }
    }
}

void print_objects(void) {
    int i;
    for (i = 0; i < num_objects; i++) {
        printf("Object %d: %s (%f, %f km)\n", i, objects[i].name, objects[i].ra, objects[i].dec);
    }
}

int main(void) {
    srand(time(NULL));
    init_database();

    // Add some objects
    obj_t obj1 = {"Sun", 0.0, 0.0, 149597870.7};
    obj_t obj2 = {"Earth", 0.0, 0.0, 149597870.7};
    obj_t obj3 = {"Mars", 0.0, 0.0, 21000000.0};
    obj_t obj4 = {"Venus", 0.0, 0.0, 108208550.0};
    obj_t obj5 = {"Jupiter", 0.0, 0.0, 714920000.0};
    add_object(&obj1);
    add_object(&obj2);
    add_object(&obj3);
    add_object(&obj4);
    add_object(&obj5);

    // Query objects within a certain distance
    double distance = 1000.0;
    char *name = "Earth";
    query_objects(distance, name);

    // Print all objects
    print_objects();

    return 0;
}