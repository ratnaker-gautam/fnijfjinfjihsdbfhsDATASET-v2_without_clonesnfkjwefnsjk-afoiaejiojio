//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_DEPARTMENTS 10
#define MAX_EMPLOYEES 20

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    char position[MAX_NAME_LENGTH];
} Employee;

typedef struct {
    int id;
    char name[MAX_NAME_LENGTH];
    Employee employees[MAX_EMPLOYEES];
    int employee_count;
} Department;

typedef struct {
    Department departments[MAX_DEPARTMENTS];
    int department_count;
} Organization;

void initializeOrganization(Organization* org) {
    org->department_count = 0;
}

void addDepartment(Organization* org, const char* name) {
    if (org->department_count < MAX_DEPARTMENTS) {
        Department* dept = &org->departments[org->department_count++];
        dept->id = org->department_count;
        strncpy(dept->name, name, MAX_NAME_LENGTH);
        dept->employee_count = 0;
    } else {
        printf("Cannot add more departments. Maximum reached.\n");
    }
}

void addEmployeeToDepartment(Organization* org, int dept_id, int emp_id, const char* name, const char* position) {
    if (dept_id <= 0 || dept_id > org->department_count) {
        printf("Invalid department ID %d\n", dept_id);
        return;
    }
    
    Department* dept = &org->departments[dept_id - 1];
    if (dept->employee_count < MAX_EMPLOYEES) {
        Employee* emp = &dept->employees[dept->employee_count++];
        emp->id = emp_id;
        strncpy(emp->name, name, MAX_NAME_LENGTH);
        strncpy(emp->position, position, MAX_NAME_LENGTH);
    } else {
        printf("Cannot add more employees to department %s. Maximum reached.\n", dept->name);
    }
}

void listDepartments(Organization* org) {
    printf("Departments:\n");
    for (int i = 0; i < org->department_count; i++) {
        printf("ID: %d - Name: %s - Employees: %d\n", 
               org->departments[i].id, 
               org->departments[i].name, 
               org->departments[i].employee_count);
    }
}

void listEmployeesInDepartment(Organization* org, int dept_id) {
    if (dept_id <= 0 || dept_id > org->department_count) {
        printf("Invalid department ID %d\n", dept_id);
        return;
    }
    
    Department* dept = &org->departments[dept_id - 1];
    printf("Employees in Department %s:\n", dept->name);
    for (int i = 0; i < dept->employee_count; i++) {
        printf("ID: %d - Name: %s - Position: %s\n",
               dept->employees[i].id, 
               dept->employees[i].name, 
               dept->employees[i].position);
    }
}

int main() {
    Organization org;
    initializeOrganization(&org);

    addDepartment(&org, "Human Resources");
    addDepartment(&org, "IT");
    addDepartment(&org, "Marketing");

    addEmployeeToDepartment(&org, 1, 101, "Alice Smith", "HR Manager");
    addEmployeeToDepartment(&org, 1, 102, "Bob Johnson", "Recruiter");

    addEmployeeToDepartment(&org, 2, 201, "Charlie Brown", "Software Engineer");
    addEmployeeToDepartment(&org, 2, 202, "David Wilson", "SysAdmin");

    addEmployeeToDepartment(&org, 3, 301, "Eva Green", "Marketing Specialist");
    
    listDepartments(&org);
    printf("\n");
    listEmployeesInDepartment(&org, 1);
    printf("\n");
    listEmployeesInDepartment(&org, 2);
    printf("\n");
    listEmployeesInDepartment(&org, 3);

    return 0;
}