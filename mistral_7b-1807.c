//MISTRAL-7B DATASET v1.0 Category: Graph representation ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
    char name[20];
    int age;
} Person;

typedef struct {
    Person lover;
    int loveLevel;
} Romeo;

typedef struct {
    Person lover;
    int hateLevel;
} Juliet;

void printName(Person p) {
    printf("%s\n", p.name);
}

void setName(Person *p, char *name) {
    strcpy(p->name, name);
}

void setAge(Person *p, int age) {
    p->age = age;
}

void setLover(Romeo *r, Person p) {
    r->lover = p;
}

void setLoveLevel(Romeo *r, int level) {
    r->loveLevel = level;
}

void setHater(Juliet *j, Person p) {
    j->lover = p;
}

void setHateLevel(Juliet *j, int level) {
    j->hateLevel = level;
}

int main() {
    Person romeo = {"Romeo", 20};
    Person juliet = {"Juliet", 18};

    Romeo romeoObj;
    Juliet julietObj;

    setName(&romeoObj.lover, "Juliet");
    setAge(&romeoObj.lover, 18);
    setLoveLevel(&romeoObj, 100);

    setName(&julietObj.lover, "Romeo");
    setAge(&julietObj.lover, 20);
    setHateLevel(&julietObj, 100);

    setLover(&romeoObj, romeo);
    setLover(&julietObj, juliet);

    if (romeoObj.loveLevel > 50 && julietObj.hateLevel > 50) {
        printf("Romeo and Juliet: A tragic love story.\n");
        printf("Romeo's love level: %d\n", romeoObj.loveLevel);
        printf("Juliet's hate level: %d\n", julietObj.hateLevel);
    } else {
        printf("Romeo and Juliet: A sweet love story.\n");
        printf("Romeo's love level: %d\n", romeoObj.loveLevel);
        printf("Juliet's hate level: %d\n", julietObj.hateLevel);
    }

    return 0;
}