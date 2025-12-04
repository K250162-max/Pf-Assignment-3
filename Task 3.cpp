#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int id;
    char name[20];
    char designation[20];
    int salary;
} Employee;

void searchEmployee(Employee emp[], int n) {
    int choice;
    printf("\nSearch Employee by:\n1. ID\n2. Name\nEnter choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        int searchId;
        printf("Enter Employee ID: ");
        scanf("%d", &searchId);
        int found = 0;
        for (int i = 0; i < n; i++) {
            if (emp[i].id == searchId) {
                printf("\nEmployee Found:\n");
                printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %d\n", emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
                found = 1;
                break;
            }
        }
        if (!found) printf("Employee with ID %d not found.\n", searchId);
    } else if (choice == 2) {
        char searchName[20];
        printf("Enter Employee Name: ");
        scanf(" %[^\n]", searchName);
        int found = 0;
        for (int i = 0; i < n; i++) {
            if (strcmp(emp[i].name, searchName) == 0) {
                printf("\nEmployee Found:\n");
                printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %d\n", emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
                found = 1;
                break;
            }
        }
        if (!found) printf("Employee with Name \"%s\" not found.\n", searchName);
    } else {
        printf("Invalid choice.\n");
    }
}

void findHighSalary(Employee emp[], int n) {
    int maxSalary = emp[0].salary;
    int maxIndex = 0;
    for (int i = 1; i < n; i++) {
        if (emp[i].salary > maxSalary) {
            maxSalary = emp[i].salary;
            maxIndex = i;
        }
    }
    printf("\nHighest Salary Employee:\n");
    printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %d\n", emp[maxIndex].id, emp[maxIndex].name, emp[maxIndex].designation, emp[maxIndex].salary);
}

void displayEmployees(Employee emp[], int n) {
    printf("\nAll Employees Information:\n");
    for (int i = 0; i < n; i++) {
        printf("ID: %d\nName: %s\nDesignation: %s\nSalary: %d\n\n", emp[i].id, emp[i].name, emp[i].designation, emp[i].salary);
    }
}

void giveBonus(Employee emp[], int n, int threshold) {
    for (int i = 0; i < n; i++) {
        if (emp[i].salary < threshold) {
            emp[i].salary = emp[i].salary * 1.10;
        }
    }
    printf("\nSalaries updated with 10%% bonus for employees earning below %d.\n", threshold);
}

int main() {
    int n;
    printf("Enter number of employees: ");
    scanf("%d", &n);

    Employee emp[MAX];

    for (int i = 0; i < n; i++) {
        printf("\nEnter employee information\n");
        printf("Enter ID: ");
        scanf("%d", &emp[i].id);
        printf("Enter Name: ");
        scanf(" %[^\n]", emp[i].name);
        printf("Enter Designation: ");
        scanf(" %[^\n]", emp[i].designation);
        printf("Enter Salary: ");
        scanf("%d", &emp[i].salary);
    }

    displayEmployees(emp, n);
    findHighSalary(emp, n);
    searchEmployee(emp, n);
    giveBonus(emp, n, 50000);
    printf("\nUpdated Employee Records:\n");
    displayEmployees(emp, n);

    return 0;
}

