//Falcon2-11B DATASET v1.0 Category: Syntax parsing ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>

#define MAX_JSON_LEN 10000

struct thread_args {
    char* json_str;
    int* count;
};

struct json_node {
    char* name;
    struct json_node* value;
    struct json_node* next;
};

struct json_node* parse_json(char* json_str) {
    struct json_node* head = NULL;
    struct json_node* curr = NULL;
    struct json_node* new_node = NULL;

    char* token = strtok(json_str, "{");
    while (token!= NULL) {
        new_node = (struct json_node*)malloc(sizeof(struct json_node));
        new_node->name = strdup(token);
        token = strtok(NULL, "}");
        if (token!= NULL) {
            new_node->value = parse_json(token);
            token = strtok(NULL, ",");
            if (token!= NULL) {
                new_node->next = curr;
                curr = new_node;
            }
        }
    }

    return head;
}

void* parse_thread(void* args) {
    struct thread_args* targs = (struct thread_args*)args;
    struct json_node* json = parse_json(targs->json_str);

    int count = 0;
    for (struct json_node* curr = json; curr!= NULL; curr = curr->next) {
        count++;
    }
    *targs->count = count;

    pthread_exit(NULL);
}

int main() {
    int count;
    char* json_str = "{ \"name\": \"John\", \"age\": 30, \"city\": \"New York\" }";
    pthread_t thread;

    struct thread_args targs = {.json_str = json_str,.count = &count };
    pthread_create(&thread, NULL, parse_thread, &targs);
    pthread_join(thread, NULL);

    printf("Number of nodes: %d\n", count);

    return 0;
}