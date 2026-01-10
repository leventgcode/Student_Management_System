#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------- LINKED LIST STRUCT ---------- */
typedef struct Student {
    int id;
    char name[50];
    int age;
    struct Student *next;
} Student;

/* ---------- FUNCTION PROTOTYPES ---------- */
void menu();
Student* loadFromFile();
void saveToFile(Student *head);
int isIdExists(Student *head, int id);
Student* addStudent(Student *head);
void listStudents(Student *head);
Student* deleteStudent(Student *head, int id);
void updateStudent(Student *head, int id);

/* ---------- MENU ---------- */
void menu() {
    printf("\n=== STUDENT MANAGEMENT SYSTEM ===\n");
    printf("1. Add Student\n");
    printf("2. List Students\n");
    printf("3. Delete Student\n");
    printf("4. Update Student\n");
    printf("0. Exit\n");
    printf("Select: ");
}

/* ---------- LOAD FROM FILE ---------- */
Student* loadFromFile() {
    FILE *file = fopen("students.dat", "rb");
    if (!file) return NULL;

    Student temp;
    Student *head = NULL;

    while (fread(&temp, sizeof(Student) - sizeof(Student*), 1, file)) {
        Student *newNode = (Student*)malloc(sizeof(Student));
        *newNode = temp;
        newNode->next = head;
        head = newNode;
    }

    fclose(file);
    return head;
}

/* ---------- SAVE TO FILE ---------- */
void saveToFile(Student *head) {
    FILE *file = fopen("students.dat", "wb");
    if (!file) return;

    while (head) {
        fwrite(head, sizeof(Student) - sizeof(Student*), 1, file);
        head = head->next;
    }

    fclose(file);
}

/* ---------- CHECK ID ---------- */
int isIdExists(Student *head, int id) {
    while (head) {
        if (head->id == id)
            return 1;
        head = head->next;
    }
    return 0;
}

/* ---------- ADD STUDENT ---------- */
Student* addStudent(Student *head) {
    Student *newStudent = (Student*)malloc(sizeof(Student));
    if (!newStudent) {
        printf("Memory allocation failed!\n");
        return head;
    }

    printf("ID: ");
    scanf("%d", &newStudent->id);

    if (isIdExists(head, newStudent->id)) {
        printf("This ID already exists!\n");
        free(newStudent);
        return head;
    }

    printf("Name: ");
    scanf(" %49[^\n]", newStudent->name);

    printf("Age: ");
    scanf("%d", &newStudent->age);

    newStudent->next = head;
    head = newStudent;

    printf("Student added successfully.\n");
    return head;
}

/* ---------- LIST STUDENTS ---------- */
void listStudents(Student *head) {
    if (!head) {
        printf("No records found.\n");
        return;
    }

    printf("\n--- Student List ---\n");
    while (head) {
        printf("ID: %d | Name: %s | Age: %d\n",
               head->id, head->name, head->age);
        head = head->next;
    }
}

/* ---------- DELETE STUDENT ---------- */
Student* deleteStudent(Student *head, int id) {
    Student *temp = head, *prev = NULL;

    while (temp && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (!temp) {
        printf("Student not found.\n");
        return head;
    }

    if (!prev)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);
    printf("Student deleted successfully.\n");
    return head;
}

/* ---------- UPDATE STUDENT ---------- */
void updateStudent(Student *head, int id) {
    while (head) {
        if (head->id == id) {
            printf("New name: ");
            scanf(" %49[^\n]", head->name);

            printf("New age: ");
            scanf("%d", &head->age);

            printf("Student updated successfully.\n");
            return;
        }
        head = head->next;
    }

    printf("Student not found.\n");
}

/* ---------- MAIN ---------- */
int main() {
    Student *head = loadFromFile();
    int choice, id;

    do {
        menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                head = addStudent(head);
                break;
            case 2:
                listStudents(head);
                break;
            case 3:
                printf("Enter ID to delete: ");
                scanf("%d", &id);
                head = deleteStudent(head, id);
                break;
            case 4:
                printf("Enter ID to update: ");
                scanf("%d", &id);
                updateStudent(head, id);
                break;
            case 0:
                saveToFile(head);
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice != 0);

    return 0;
}
