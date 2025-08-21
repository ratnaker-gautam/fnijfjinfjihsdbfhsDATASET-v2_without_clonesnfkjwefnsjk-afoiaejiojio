//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int id;
    char name[32];
} Person;

void printPerson(const Person* person) {
    printf("ID: %d, Name: %s\n", person->id, person->name);
}

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
#endif

void cPrintMessage() {
    printf("This is a C function printed from C code.\n");
}

#ifdef __cplusplus
}
#endif

int main() {
    Person p = {1, "John Doe"};
    printPerson(&p);
    cPrintMessage();

    return EXIT_SUCCESS;
}

#ifdef __cplusplus
extern "C" {
#endif

void printMessage() {
    printf("This is a C++ function printed from C code.\n");
}

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
int main() {
    cPrintMessage();
    printPerson((Person*)malloc(sizeof(Person))); // Allocate memory on the heap and pass a C struct to C++ code

    return EXIT_SUCCESS;
}
#endif