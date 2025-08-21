//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    bool isAlive;
} Person;

void printPerson(Person p) {
    printf("%s (%d years old) %s\n", p.name, p.age, p.isAlive ? "is alive" : "is dead");
}

Person createPerson(const char* name, int age) {
    Person newPerson;
    strcpy(newPerson.name, name);
    newPerson.age = age;
    newPerson.isAlive = true;
    return newPerson;
}

void meetAndFallInLove(Person* person1, Person* person2) {
    printf("%s meets %s and falls in love!\n", person1->name, person2->name);
    person1->isAlive = false;
    person2->isAlive = false;
}

int main() {
    Person romeo = createPerson("Romeo Montague", 16);
    Person juliet = createPerson("Juliet Capulet", 13);

    printf("Romeo's family: Montague\n");
    printf("Juliet's family: Capulet\n");

    printf("-------------------------------\n");

    printf("%s: I see %s, the fairest lady in Verona.\n", romeo.name, juliet.name);
    printf("%s: Who art thou?\n", juliet.name);
    printf("%s: A Montague.\n", romeo.name);
    printf("%s: O cursed name! It stinks and bites\n", juliet.name);
    printf("%s: Like an onion in the nostril,\n", juliet.name);
    printf("%s: I will have my revengel!\n", juliet.name);
    printf("%s: Deny thy father and refuse thy name;\n", juliet.name);
    printf("%s: Or, if thou wilt not, be but sworn my love,\n", romeo.name);
    printf("%s: And I'll no longer be a Capulet.\n", juliet.name);

    printf("-------------------------------\n");

    meetAndFallInLove(&romeo, &juliet);

    printf("-------------------------------\n");

    printf("%s and %s are now together in eternal love...\n", romeo.name, juliet.name);

    printPerson(romeo);
    printPerson(juliet);

    return 0;
}