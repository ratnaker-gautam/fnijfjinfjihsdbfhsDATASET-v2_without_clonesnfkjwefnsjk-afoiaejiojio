//LLAMA2-13B DATASET v1.0 Category: Memory management ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_OBJECTS 100
#define MAX_STRING_LENGTH 20

typedef struct {
    int id;
    char name[MAX_STRING_LENGTH];
} object_t;

typedef struct {
    object_t objects[MAX_OBJECTS];
    int num_objects;
} memory_pool_t;

void init_memory_pool(memory_pool_t* pool) {
    pool->num_objects = 0;
    memset(pool->objects, 0, sizeof(object_t) * MAX_OBJECTS);
}

object_t* create_object(memory_pool_t* pool, const char* name) {
    int i = pool->num_objects++;
    if (i >= MAX_OBJECTS) {
        fprintf(stderr, "Maximum number of objects reached\n");
        return NULL;
    }

    pool->objects[i].id = i;
    strcpy(pool->objects[i].name, name);
    return &pool->objects[i];
}

void destroy_object(memory_pool_t* pool, object_t* object) {
    int i = object->id;
    if (i < pool->num_objects) {
        pool->num_objects--;
        memset(pool->objects + i, 0, sizeof(object_t));
    }
}

void print_objects(memory_pool_t* pool) {
    for (int i = 0; i < pool->num_objects; i++) {
        printf("%d: %s\n", pool->objects[i].id, pool->objects[i].name);
    }
}

int main() {
    memory_pool_t pool;
    init_memory_pool(&pool);

    object_t* obj1 = create_object(&pool, "Object 1");
    object_t* obj2 = create_object(&pool, "Object 2");
    object_t* obj3 = create_object(&pool, "Object 3");

    print_objects(&pool);

    destroy_object(&pool, obj1);
    print_objects(&pool);

    destroy_object(&pool, obj2);
    print_objects(&pool);

    destroy_object(&pool, obj3);
    print_objects(&pool);

    return 0;
}