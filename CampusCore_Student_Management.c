/*
 * CAMPUSCORE - STUDENT MANAGEMENT MODULE
 * Standalone version for the Programming Fundamentals C semester project.
 *
 * Features:
 * 1. Add a student
 * 2. View all students
 * 3. Search for a student by ID
 * 4. Update student information
 * 5. Delete a student record
 *
 * Note: Records are stored in an array and remain available only while
 * the program is running. No file/database storage is used.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_STUDENTS 100
#define NAME_LENGTH 60
#define CLASS_LENGTH 30
#define PHONE_LENGTH 20

typedef struct {
    int id;
    char name[NAME_LENGTH];
    int age;
    char className[CLASS_LENGTH];
    char phone[PHONE_LENGTH];
} Student;

Student students[MAX_STUDENTS];
int studentCount = 0;

void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard remaining input */
    }
}

void readLine(const char *prompt, char *buffer, int size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int readInt(const char *prompt) {
    int value;
    int result;

    while (1) {
        printf("%s", prompt);
        result = scanf("%d", &value);
        clearInputBuffer();

        if (result == 1) {
            return value;
        }

        printf("Invalid input. Please enter a whole number.\n");
    }
}

int findStudent(int id) {
    int i;
    for (i = 0; i < studentCount; i++) {
        if (students[i].id == id) {
            return i;
        }
    }
    return -1;
}

void addStudent(void) {
    Student newStudent;

    if (studentCount >= MAX_STUDENTS) {
        printf("\nStudent list is full. Cannot add more students.\n");
        return;
    }

    printf("\n========== ADD STUDENT ==========\n");
    newStudent.id = readInt("Enter student ID: ");

    if (findStudent(newStudent.id) != -1) {
        printf("A student with this ID already exists.\n");
        return;
    }

    readLine("Enter student name: ", newStudent.name, NAME_LENGTH);
    newStudent.age = readInt("Enter student age: ");
    readLine("Enter class/section: ", newStudent.className, CLASS_LENGTH);
    readLine("Enter phone number: ", newStudent.phone, PHONE_LENGTH);

    students[studentCount] = newStudent;
    studentCount++;

    printf("\nStudent added successfully.\n");
}

void viewStudents(void) {
    int i;

    printf("\n========== STUDENT RECORDS ==========\n");

    if (studentCount == 0) {
        printf("No student records are available.\n");
        return;
    }

    printf("%-8s %-25s %-6s %-18s %-15s\n",
           "ID", "Name", "Age", "Class", "Phone");
    printf("--------------------------------------------------------------------------\n");

    for (i = 0; i < studentCount; i++) {
        printf("%-8d %-25s %-6d %-18s %-15s\n",
               students[i].id,
               students[i].name,
               students[i].age,
               students[i].className,
               students[i].phone);
    }
}

void searchStudent(void) {
    int id;
    int index;

    printf("\n========== SEARCH STUDENT ==========\n");
    id = readInt("Enter student ID to search: ");
    index = findStudent(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    printf("\nStudent found:\n");
    printf("Student ID : %d\n", students[index].id);
    printf("Name       : %s\n", students[index].name);
    printf("Age        : %d\n", students[index].age);
    printf("Class      : %s\n", students[index].className);
    printf("Phone      : %s\n", students[index].phone);
}

void updateStudent(void) {
    int id;
    int index;

    printf("\n========== UPDATE STUDENT ==========\n");
    id = readInt("Enter student ID to update: ");
    index = findStudent(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    printf("Enter the updated information:\n");
    readLine("New student name: ", students[index].name, NAME_LENGTH);
    students[index].age = readInt("New age: ");
    readLine("New class/section: ",
             students[index].className, CLASS_LENGTH);
    readLine("New phone number: ",
             students[index].phone, PHONE_LENGTH);

    printf("\nStudent record updated successfully.\n");
}

void deleteStudent(void) {
    int id;
    int index;
    int i;

    printf("\n========== DELETE STUDENT ==========\n");
    id = readInt("Enter student ID to delete: ");
    index = findStudent(id);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    for (i = index; i < studentCount - 1; i++) {
        students[i] = students[i + 1];
    }

    studentCount--;
    printf("Student record deleted successfully.\n");
}

void studentManagement(void) {
    int choice;

    do {
        printf("\n====================================\n");
        printf("       CAMPUSCORE - STUDENTS        \n");
        printf("====================================\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("0. Back to Main Menu\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                viewStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                updateStudent();
                break;
            case 5:
                deleteStudent();
                break;
            case 0:
                printf("Returning to menu...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);
}

int main(void) {
    int choice;

    do {
        printf("\n====================================\n");
        printf("       CAMPUSCORE - STUDENTS        \n");
        printf("====================================\n");
        printf("1. Student Management\n");
        printf("0. Exit\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                studentManagement();
                break;
            case 0:
                printf("Exiting Student Management.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}
