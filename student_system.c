#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[50];
    int age;
} Student;

void menu() {
    printf("\n=== STUDENT MANAGEMENT SYSTEM ===\n");
    printf("1. Add Student\n");
    printf("2. List Students\n");
    printf("0. Exit\n");
    printf("Select: ");
}

void addStudent() {
    FILE *file = fopen("students.dat", "ab");
    if (file == NULL) {
        printf("File could not be opened!\n");
        return;
    }

    Student s;

    printf("ID: ");
    scanf("%d", &s.id);

    printf("Name: ");
    scanf(" %49[^\n]", s.name);

    printf("Age: ");
    scanf("%d", &s.age);

    fwrite(&s, sizeof(Student), 1, file);
    fclose(file);

    printf("Student added successfully.\n");
}

void listStudents() {
    FILE *file = fopen("students.dat", "rb");
    if (file == NULL) {
        printf("No records found.\n");
        return;
    }

    Student s;

    printf("\n--- Student List ---\n");
    while (fread(&s, sizeof(Student), 1, file)) {
        printf("ID: %d | Name: %s | Age: %d\n",
               s.id, s.name, s.age);
    }

    fclose(file);
}

int main() {
    int choice;

    do {
        menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                listStudents();
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}
