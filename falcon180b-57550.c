//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int age;
    char *gender;
} Person;

typedef struct {
    char *title;
    char *author;
    int pages;
    char *genre;
} Book;

typedef struct {
    char *make;
    char *model;
    int year;
    char *color;
} Car;

void print_person(Person *p) {
    printf("Name: %s\n", p->name);
    printf("Age: %d\n", p->age);
    printf("Gender: %s\n", p->gender);
}

void print_book(Book *b) {
    printf("Title: %s\n", b->title);
    printf("Author: %s\n", b->author);
    printf("Pages: %d\n", b->pages);
    printf("Genre: %s\n", b->genre);
}

void print_car(Car *c) {
    printf("Make: %s\n", c->make);
    printf("Model: %s\n", c->model);
    printf("Year: %d\n", c->year);
    printf("Color: %s\n", c->color);
}

int main() {
    // Example usage
    Person p = {.name = "John Doe",.age = 30,.gender = "Male" };
    Book b = {.title = "To Kill a Mockingbird",.author = "Harper Lee",.pages = 281,.genre = "Fiction" };
    Car c = {.make = "Toyota",.model = "Camry",.year = 2020,.color = "Blue" };

    print_person(&p);
    print_book(&b);
    print_car(&c);

    return 0;
}