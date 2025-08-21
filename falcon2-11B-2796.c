//Falcon2-11B DATASET v1.0 Category: Building a JSON Parser ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define JSON_BUF_SIZE 1024

typedef struct {
    char* name;
    int age;
} Person;

typedef struct {
    char* name;
    int num_people;
    Person* people;
} JSON;

int json_parse(const char* json_str, JSON* json) {
    char* ptr = json_str;
    int len = strlen(json_str);
    int i = 0;
    int j = 0;

    json->name = malloc(sizeof(char) * (len + 1));
    strncpy(json->name, ptr, len);
    json->name[len] = '\0';

    ptr = json_str + len + 1;
    i = 0;
    while (*ptr!= '\0' && *ptr!= '{' && *ptr!= '}') {
        json->people = realloc(json->people, (json->num_people + 1) * sizeof(Person));
        if (!json->people) {
            return -1;
        }
        json->people[json->num_people].name = malloc(sizeof(char) * (len + 1));
        strncpy(json->people[json->num_people].name, ptr, len);
        json->people[json->num_people].name[len] = '\0';
        json->num_people++;
        ptr += len + 1;
        len = 0;
        while (*ptr!= ',' && *ptr!= '}') {
            if (*ptr == '\"') {
                ptr++;
                while (*ptr!= '\"' && *ptr!= '\0') {
                    ptr++;
                }
                len = ptr - json_str;
            }
            else {
                if (*ptr == ':') {
                    ptr++;
                    len = ptr - json_str;
                }
                else {
                    len = 0;
                }
            }
            if (*ptr == ',' || *ptr == '}') {
                ptr++;
                break;
            }
            ptr++;
        }
    }

    if (*ptr == '}') {
        json->num_people++;
    }
    else if (*ptr!= ',') {
        json->num_people--;
    }

    return 0;
}

int main() {
    JSON json;
    json_parse("{\"name\":\"John\",\"age\":30}", &json);
    printf("Name: %s\n", json.name);
    printf("Number of people: %d\n", json.num_people);
    for (int i = 0; i < json.num_people; i++) {
        printf("Name: %s\n", json.people[i].name);
    }
    return 0;
}