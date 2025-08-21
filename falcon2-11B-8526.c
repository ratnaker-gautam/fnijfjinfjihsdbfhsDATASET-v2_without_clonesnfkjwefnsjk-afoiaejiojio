//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_ROWS 10
#define MAX_COLUMNS 5

typedef struct {
    char name[50];
    int age;
    char gender[5];
    char address[100];
} Student;

typedef struct {
    int id;
    char name[50];
    int age;
    char gender[5];
    char address[100];
    char major[50];
    int gpa;
} Professor;

typedef struct {
    int id;
    char name[50];
    int age;
    char gender[5];
    char address[100];
    char email[100];
    char phone[15];
    int salary;
} Employee;

typedef struct {
    int id;
    char name[50];
    int age;
    char gender[5];
    char address[100];
    char email[100];
    char phone[15];
    int salary;
    char department[50];
    char position[50];
} Manager;

int main() {
    // Create students
    Student student1 = {
       .name = "John Doe",
       .age = 20,
       .gender = "Male",
       .address = "123 Main St"
    };

    Student student2 = {
       .name = "Jane Smith",
       .age = 22,
       .gender = "Female",
       .address = "456 Elm St"
    };

    // Create professors
    Professor professor1 = {
       .id = 1,
       .name = "Dr. Jane Smith",
       .age = 40,
       .gender = "Female",
       .address = "456 Elm St",
       .major = "Computer Science",
       .gpa = 4.0
    };

    Professor professor2 = {
       .id = 2,
       .name = "Dr. John Doe",
       .age = 35,
       .gender = "Male",
       .address = "123 Main St",
       .major = "Mathematics",
       .gpa = 3.8
    };

    // Create employees
    Employee employee1 = {
       .id = 1,
       .name = "John Smith",
       .age = 25,
       .gender = "Male",
       .address = "456 Elm St",
       .email = "john.smith@example.com",
       .phone = "555-1234",
       .salary = 50000
    };

    Employee employee2 = {
       .id = 2,
       .name = "Jane Doe",
       .age = 30,
       .gender = "Female",
       .address = "789 Oak St",
       .email = "jane.doe@example.com",
       .phone = "555-5678",
       .salary = 60000
    };

    // Create managers
    Manager manager1 = {
       .id = 1,
       .name = "John Smith",
       .age = 35,
       .gender = "Male",
       .address = "456 Elm St",
       .email = "john.smith@example.com",
       .phone = "555-1234",
       .salary = 80000,
       .department = "HR",
       .position = "Director"
    };

    Manager manager2 = {
       .id = 2,
       .name = "Jane Doe",
       .age = 40,
       .gender = "Female",
       .address = "789 Oak St",
       .email = "jane.doe@example.com",
       .phone = "555-5678",
       .salary = 90000,
       .department = "IT",
       .position = "Manager"
    };

    // Print student information
    printf("Student 1: %s, Age: %d, Gender: %s, Address: %s\n",
           student1.name, student1.age, student1.gender, student1.address);
    printf("Student 2: %s, Age: %d, Gender: %s, Address: %s\n",
           student2.name, student2.age, student2.gender, student2.address);

    // Print professor information
    printf("Professor 1: %s, Age: %d, Gender: %s, Address: %s, Major: %s, GPA: %f\n",
           professor1.name, professor1.age, professor1.gender, professor1.address, professor1.major, professor1.gpa);
    printf("Professor 2: %s, Age: %d, Gender: %s, Address: %s, Major: %s, GPA: %f\n",
           professor2.name, professor2.age, professor2.gender, professor2.address, professor2.major, professor2.gpa);

    // Print employee information
    printf("Employee 1: %s, Age: %d, Gender: %s, Address: %s, Email: %s, Phone: %s, Salary: %d\n",
           employee1.name, employee1.age, employee1.gender, employee1.address, employee1.email, employee1.phone, employee1.salary);
    printf("Employee 2: %s, Age: %d, Gender: %s, Address: %s, Email: %s, Phone: %s, Salary: %d\n",
           employee2.name, employee2.age, employee2.gender, employee2.address, employee2.email, employee2.phone, employee2.salary);

    // Print manager information
    printf("Manager 1: %s, Age: %d, Gender: %s, Address: %s, Email: %s, Phone: %s, Salary: %d, Department: %s, Position: %s\n",
           manager1.name, manager1.age, manager1.gender, manager1.address, manager1.email, manager1.phone, manager1.salary, manager1.department, manager1.position);
    printf("Manager 2: %s, Age: %d, Gender: %s, Address: %s, Email: %s, Phone: %s, Salary: %d, Department: %s, Position: %s\n",
           manager2.name, manager2.age, manager2.gender, manager2.address, manager2.email, manager2.phone, manager2.salary, manager2.department, manager2.position);

    return 0;
}