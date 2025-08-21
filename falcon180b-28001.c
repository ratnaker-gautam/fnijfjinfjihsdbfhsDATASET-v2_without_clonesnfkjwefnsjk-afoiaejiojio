//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int age;
    char *gender;
    char *occupation;
} Person;

typedef struct {
    char *title;
    char *author;
    int publication_year;
} Book;

typedef struct {
    char *make;
    char *model;
    int year;
} Car;

void print_person(Person *p) {
    printf("Name: %s\n", p->name);
    printf("Age: %d\n", p->age);
    printf("Gender: %s\n", p->gender);
    printf("Occupation: %s\n", p->occupation);
}

void print_book(Book *b) {
    printf("Title: %s\n", b->title);
    printf("Author: %s\n", b->author);
    printf("Publication Year: %d\n", b->publication_year);
}

void print_car(Car *c) {
    printf("Make: %s\n", c->make);
    printf("Model: %s\n", c->model);
    printf("Year: %d\n", c->year);
}

int main() {
    Person p1 = {
       .name = "John Doe",
       .age = 30,
       .gender = "Male",
       .occupation = "Engineer"
    };

    Person p2 = {
       .name = "Jane Smith",
       .age = 25,
       .gender = "Female",
       .occupation = "Doctor"
    };

    Book b1 = {
       .title = "The Great Gatsby",
       .author = "F. Scott Fitzgerald",
       .publication_year = 1925
    };

    Book b2 = {
       .title = "To Kill a Mockingbird",
       .author = "Harper Lee",
       .publication_year = 1960
    };

    Car c1 = {
       .make = "Ford",
       .model = "Mustang",
       .year = 1964
    };

    Car c2 = {
       .make = "Chevrolet",
       .model = "Corvette",
       .year = 1953
    };

    print_person(&p1);
    print_person(&p2);

    print_book(&b1);
    print_book(&b2);

    print_car(&c1);
    print_car(&c2);

    return 0;
}