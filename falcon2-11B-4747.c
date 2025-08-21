//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_JSON_SIZE 1000

typedef struct json_object {
    char *key;
    char *value;
    struct json_object *next;
} json_object;

void add_json_object(json_object **head, const char *key, const char *value) {
    json_object *new_obj = (json_object *)malloc(sizeof(json_object));
    new_obj->key = strdup(key);
    new_obj->value = strdup(value);
    new_obj->next = *head;
    *head = new_obj;
}

void print_json_object(json_object *obj) {
    printf("{\n");
    while (obj!= NULL) {
        printf("  %s: %s\n", obj->key, obj->value);
        obj = obj->next;
    }
    printf("}\n");
}

int main() {
    FILE *fp;
    char buffer[MAX_JSON_SIZE];
    json_object *head = NULL;

    // Open the JSON file for reading
    fp = fopen("data.json", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Read the JSON file into the buffer
    fgets(buffer, MAX_JSON_SIZE, fp);

    // Parse the JSON into a linked list of objects
    char *ptr = strtok(buffer, ",");
    while (ptr!= NULL) {
        json_object *obj = (json_object *)malloc(sizeof(json_object));
        obj->key = strdup(ptr);
        add_json_object(&head, obj->key, obj->value);
        ptr = strtok(NULL, ",");
    }

    // Print out the JSON in a readable format
    print_json_object(head);

    // Clean up
    fclose(fp);
    while (head!= NULL) {
        json_object *tmp = head;
        head = head->next;
        free(tmp->key);
        free(tmp->value);
        free(tmp);
    }
    return 0;
}