#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char roll[10];
    char dept[50];
    int year;
    float cgpa;
} Student;

Student *students = NULL;
int studentCount = 0;

void loadFromFile(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        students = NULL;
        studentCount = 0;
        return; 
    }
    if (fread(&studentCount, sizeof(int), 1, fp) != 1) {
        studentCount = 0;
        students = NULL;
        fclose(fp);
        return; 
    }
    if (studentCount > 0) {
        students = malloc(studentCount * sizeof(Student));
        if (!students) {
            printf("Memory allocation failed!\n");
            studentCount = 0;
            fclose(fp);
            return;
        }
        if (fread(students, sizeof(Student), studentCount, fp) != studentCount) {
            printf("Error reading student data from file.\n");
            free(students);
            students = NULL;
            studentCount = 0;
        }
    } else {
        students = NULL; 
    }
    fclose(fp);
}


void saveToFile(const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        printf("Unable to open file for writing!\n");
        return;
    }

    fwrite(&studentCount, sizeof(int), 1, fp);
    if (studentCount > 0) {
        fwrite(students, sizeof(Student), studentCount, fp);
    }

    fclose(fp);
}

void addStudent() {
    Student *temp = realloc(students, (studentCount + 1) * sizeof(Student));
    if (!temp) {
        printf("Memory allocation failed!\n");
        return;
    }
    students = temp;

    Student *s = &students[studentCount];
    printf("Enter Name: ");
    scanf(" %[^\n]", s->name);
    printf("Enter Roll Number: ");
    scanf("%s", s->roll);
    printf("Enter Department: ");
    scanf(" %[^\n]", s->dept);
    printf("Enter Year: ");
    scanf("%d", &s->year);
    printf("Enter CGPA: ");
    scanf("%f", &s->cgpa);

    studentCount++;
}

void displayStudents() {
    if (studentCount == 0) {
        printf("No records found.\n");
        return;
    }

    for (int i = 0; i < studentCount; i++) {
        printf("%d. %s | %s | %s | Year: %d | CGPA: %.2f\n",
               i + 1, students[i].name, students[i].roll,
               students[i].dept, students[i].year, students[i].cgpa);
    }
}

void updateStudent() {
    char roll[10];
    printf("Enter Roll Number to update: ");
    scanf("%s", roll);

    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].roll, roll) == 0) {
            printf("Enter new Name: ");
            scanf(" %[^\n]", students[i].name);
            printf("Enter new Department: ");
            scanf(" %[^\n]", students[i].dept);
            printf("Enter new Year: ");
            scanf("%d", &students[i].year);
            printf("Enter new CGPA: ");
            scanf("%f", &students[i].cgpa);
            printf("Student updated.\n");
            return;
        }
    }

    printf("Student not found.\n");
}

void deleteStudent() {
    char roll[10];
    printf("Enter Roll Number to delete: ");
    scanf("%s", roll);

    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].roll, roll) == 0) {
            for (int j = i; j < studentCount - 1; j++) {
                students[j] = students[j + 1];
            }
            studentCount--;
            if (studentCount > 0) {
                Student *temp = realloc(students, studentCount * sizeof(Student));
                if (!temp) {
                    printf("Memory reallocation failed!\n");
                    return;
                }
                students = temp;
            } else {
                free(students);
                students = NULL;
            }
            printf("Student deleted.\n");
            return;
        }
    }

    printf("Student not found.\n");
}

int main() {
    int choice;
    char filename[] = "students.dat";

    loadFromFile(filename);

    while (1) {
        printf("\n1. Add Student\n2. Display Students\n3. Update Student\n4. Delete Student\n5. Save & Exit\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: updateStudent(); break;
            case 4: deleteStudent(); break;
            case 5: 
                saveToFile(filename); 
                free(students); 
                exit(0);
            default: printf("Invalid choice.\n");
        }
    }

    return 0;
}

