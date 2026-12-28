/*
 * CAMPUSCORE - TEACHER MANAGEMENT
 * Extracted from the group's School Management System C source code.
 *
 * Module responsibility: Lata
 * Functions:
 * - Add teacher
 * - View all teachers
 * - Search teacher by ID
 * - Update teacher
 *
 * The teacher records are stored in an array while the program runs.
 */

#include <stdio.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LEN 50
#define TEXT_LEN 50

typedef struct {
    int id;
    char name[NAME_LEN];
    char subject[TEXT_LEN];
} Teacher;

Teacher teachers[MAX_RECORDS];
int teacherCount = 0;

/* ---------- General input helpers (from the original project) ---------- */

void readLine(const char *prompt, char *buffer, int size) {
    int ch;
    printf("%s", prompt);

    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    if (strchr(buffer, '\n') == NULL) {
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discard extra input. */
        }
    } else {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int readInt(const char *prompt) {
    char line[100];
    char extra;
    int value;

    while (1) {
        readLine(prompt, line, sizeof(line));
        if (sscanf(line, " %d %c", &value, &extra) == 1) {
            return value;
        }
        printf("Invalid input. Please enter a whole number.\n");
    }
}

/* ---------- Teacher search helper (from the original project) ---------- */

int findTeacher(int id) {
    int i;
    for (i = 0; i < teacherCount; i++) {
        if (teachers[i].id == id) return i;
    }
    return -1;
}

/* ---------- Teacher Management: Lata ---------- */

void addTeacher(void) {
    Teacher t;

    if (teacherCount >= MAX_RECORDS) {
        printf("Teacher record limit reached.\n");
        return;
    }

    t.id = readInt("Enter teacher ID: ");
    if (t.id <= 0 || findTeacher(t.id) != -1) {
        printf("Invalid or duplicate teacher ID.\n");
        return;
    }

    readLine("Enter teacher name: ", t.name, sizeof(t.name));
    readLine("Enter teacher subject: ", t.subject, sizeof(t.subject));

    if (strlen(t.name) == 0 || strlen(t.subject) == 0) {
        printf("Invalid teacher information. Record was not added.\n");
        return;
    }

    teachers[teacherCount++] = t;
    printf("Teacher added successfully.\n");
}

void viewTeachers(void) {
    int i;

    if (teacherCount == 0) {
        printf("No teacher records found.\n");
        return;
    }

    printf("\n--- ALL TEACHERS ---\n");
    for (i = 0; i < teacherCount; i++) {
        printf("\nID: %d\nName: %s\nSubject: %s\n",
               teachers[i].id, teachers[i].name, teachers[i].subject);
    }
}

void searchTeacher(void) {
    int id = readInt("Enter teacher ID to search: ");
    int pos = findTeacher(id);

    if (pos == -1) {
        printf("Teacher not found.\n");
    } else {
        printf("\nTeacher found:\nID: %d\nName: %s\nSubject: %s\n",
               teachers[pos].id, teachers[pos].name, teachers[pos].subject);
    }
}

void updateTeacher(void) {
    int id = readInt("Enter teacher ID to update: ");
    int pos = findTeacher(id);
    char name[NAME_LEN], subject[TEXT_LEN];

    if (pos == -1) {
        printf("Teacher not found.\n");
        return;
    }

    readLine("Enter new teacher name: ", name, sizeof(name));
    readLine("Enter new subject: ", subject, sizeof(subject));

    if (strlen(name) == 0 || strlen(subject) == 0) {
        printf("Invalid information. Teacher was not updated.\n");
        return;
    }

    strcpy(teachers[pos].name, name);
    strcpy(teachers[pos].subject, subject);
    printf("Teacher record updated successfully.\n");
}

void teacherManagement(void) {
    int choice;
    do {
        printf("\n===== CAMPUSCORE: TEACHER MANAGEMENT =====\n");
        printf("1. Add Teacher\n2. View All Teachers\n");
        printf("3. Search Teacher by ID\n4. Update Teacher\n");
        printf("5. Return to Main Menu\n");
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: addTeacher(); break;
            case 2: viewTeachers(); break;
            case 3: searchTeacher(); break;
            case 4: updateTeacher(); break;
            case 5: printf("Returning to main menu...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 5);
}

/* ---------- Standalone test menu ---------- */

int main(void) {
    printf("\n====================================\n");
    printf("       CAMPUSCORE SCHOOL SYSTEM\n");
    printf("          TEACHER MANAGEMENT\n");
    printf("====================================\n");

    teacherManagement();

    return 0;
}
