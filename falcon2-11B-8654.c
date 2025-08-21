//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct json_node {
    char *key;
    char *value;
    struct json_node *next;
} json_node;

json_node *parse_json(const char *json_str) {
    json_node *head = NULL;
    json_node *cur = NULL;
    int i, j;
    char ch;

    for (i = 0; i < strlen(json_str); i++) {
        ch = json_str[i];
        if (ch == '{') {
            json_node *new_node = (json_node *) malloc(sizeof(json_node));
            new_node->key = strdup(json_str + i + 1);
            new_node->value = NULL;
            new_node->next = NULL;

            cur = head;
            for (j = 0; j < i; j++) {
                if (json_str[j] == '}') {
                    break;
                }
                cur = cur->next;
            }

            if (cur!= NULL) {
                cur->next = new_node;
            } else {
                head = new_node;
            }

            i++;
        } else if (ch == '}') {
            json_node *new_node = (json_node *) malloc(sizeof(json_node));
            new_node->key = strdup(json_str + i + 1);
            new_node->value = strdup(json_str + i + 2);
            new_node->next = NULL;

            cur = head;
            for (j = 0; j < i; j++) {
                if (json_str[j] == '}') {
                    break;
                }
                cur = cur->next;
            }

            if (cur!= NULL) {
                cur->next = new_node;
            } else {
                head = new_node;
            }

            i++;
        } else if (ch == ':') {
            json_node *new_node = (json_node *) malloc(sizeof(json_node));
            new_node->key = strdup(json_str + i + 1);
            new_node->value = strdup(json_str + i + 2);
            new_node->next = NULL;

            cur = head;
            for (j = 0; j < i; j++) {
                if (json_str[j] == '}') {
                    break;
                }
                cur = cur->next;
            }

            if (cur!= NULL) {
                cur->next = new_node;
            } else {
                head = new_node;
            }

            i++;
        } else {
            json_node *new_node = (json_node *) malloc(sizeof(json_node));
            new_node->key = strdup(json_str + i + 1);
            new_node->value = strdup(json_str + i + 2);
            new_node->next = NULL;

            cur = head;
            for (j = 0; j < i; j++) {
                if (json_str[j] == '}') {
                    break;
                }
                cur = cur->next;
            }

            if (cur!= NULL) {
                cur->next = new_node;
            } else {
                head = new_node;
            }

            i++;
        }
    }

    return head;
}

int main() {
    const char *json_str = "{\"name\":\"John\",\"age\":30,\"city\":\"New York\"}";
    json_node *head = parse_json(json_str);
    if (head == NULL) {
        printf("Failed to parse JSON\n");
        return 1;
    }

    json_node *cur = head;
    while (cur!= NULL) {
        printf("%s: %s\n", cur->key, cur->value);
        cur = cur->next;
    }

    return 0;
}