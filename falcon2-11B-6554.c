//Falcon2-11B DATASET v1.0 Category: Building a XML Parser ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_AGE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char age[MAX_AGE_LEN];
} person_t;

void parse_xml(const char* filename, person_t* persons, int max_persons) {
    FILE* xml_file = fopen(filename, "r");
    if (xml_file == NULL) {
        printf("Error opening XML file.\n");
        return;
    }

    char line[256];
    while (fgets(line, sizeof(line), xml_file)) {
        if (line[0] == '<') {
            char* tag = strstr(line, ">");
            if (tag == NULL) {
                printf("Error parsing XML file.\n");
                fclose(xml_file);
                return;
            }

            char* name = strstr(line, "name");
            if (name == NULL) {
                printf("Error parsing XML file.\n");
                fclose(xml_file);
                return;
            }

            char* age = strstr(line, "age");
            if (age == NULL) {
                printf("Error parsing XML file.\n");
                fclose(xml_file);
                return;
            }

            strncpy(persons[max_persons-1].name, line + (tag - line), MAX_NAME_LEN-1);
            strncpy(persons[max_persons-1].age, line + (age - line), MAX_AGE_LEN-1);

            max_persons--;
        }
    }

    fclose(xml_file);
}

int main() {
    person_t persons[10];
    int max_persons = 0;

    parse_xml("example.xml", persons, max_persons);

    printf("Romantic XML Parser:\n");
    for (int i = 0; i < max_persons; i++) {
        printf("Name: %s, Age: %s\n", persons[i].name, persons[i].age);
    }

    return 0;
}