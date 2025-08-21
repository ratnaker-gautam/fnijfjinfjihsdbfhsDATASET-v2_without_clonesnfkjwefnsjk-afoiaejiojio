//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// JSON parsing function
struct json_object {
    char *key;
    char *value;
    struct json_object *next;
};

typedef struct json_object json_object;

json_object *parse_json(char *json) {
    if (strlen(json) == 0) {
        return NULL;
    }

    json_object *object = NULL;

    if (json[0] == '{') {
        char *key = strtok(json, ":");
        char *value = strtok(NULL, ":");

        json_object *entry = malloc(sizeof(json_object));
        entry->key = key;
        entry->value = value;
        entry->next = object;

        object = entry;

        while ((key = strtok(NULL, ":"))!= NULL) {
            char *value = strtok(NULL, ":");

            json_object *entry = malloc(sizeof(json_object));
            entry->key = key;
            entry->value = value;
            entry->next = object;

            object = entry;
        }
    } else if (json[0] == '[') {
        char *value = strtok(json, ",");

        json_object *entry = malloc(sizeof(json_object));
        entry->key = "";
        entry->value = value;
        entry->next = object;

        object = entry;

        while ((value = strtok(NULL, ","))!= NULL) {
            json_object *entry = malloc(sizeof(json_object));
            entry->key = "";
            entry->value = value;
            entry->next = object;

            object = entry;
        }
    }

    return object;
}

int main() {
    char json[] = "{\"name\":\"John\",\"age\":30,\"city\":\"New York\"}";
    json_object *object = parse_json(json);

    if (object!= NULL) {
        printf("JSON Object: \n");
        json_object *current = object;
        while (current!= NULL) {
            printf("%s: %s\n", current->key, current->value);
            current = current->next;
        }
    }

    return 0;
}