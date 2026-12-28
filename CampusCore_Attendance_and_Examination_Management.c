/*
 * CAMPUSCORE - ATTENDANCE AND EXAMINATION MANAGEMENT
 * Extracted from the group's original School Management System C source code.
 *
 * Module responsibility: Alveera
 * Features:
 * - Mark attendance for an existing student
 * - View attendance records
 * - Add examination results for an existing student
 * - View all examination results
 * - Search examination results by student ID
 *
 * This standalone file includes a small student-registration option so the
 * attendance and examination modules can be tested independently.
 * Records are stored in arrays while the program is running.
 */

#include <stdio.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LEN 50
#define TEXT_LEN 50

typedef struct {
    int id;
    char name[NAME_LEN];
} Student;

typedef struct {
    int studentId;
    char date[TEXT_LEN];
    char status[12]; /* Present or Absent */
} Attendance;

typedef struct {
    int studentId;
    char subject[TEXT_LEN];
    float marks;
    float totalMarks;
} Exam;

Student students[MAX_RECORDS];
Attendance attendanceRecords[MAX_RECORDS];
Exam exams[MAX_RECORDS];

int studentCount = 0;
int attendanceCount = 0;
int examCount = 0;

/* ---------- General input helpers from the original project ---------- */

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

float readFloat(const char *prompt) {
    char line[100];
    char extra;
    float value;

    while (1) {
        readLine(prompt, line, sizeof(line));
        if (sscanf(line, " %f %c", &value, &extra) == 1) {
            return value;
        }
        printf("Invalid input. Please enter a number.\n");
    }
}

/* ---------- Student helper functions for standalone testing ---------- */

int findStudent(int id) {
    int i;
    for (i = 0; i < studentCount; i++) {
        if (students[i].id == id) return i;
    }
    return -1;
}

void addStudentForTesting(void) {
    Student s;

    if (studentCount >= MAX_RECORDS) {
        printf("Student record limit reached.\n");
        return;
    }

    s.id = readInt("Enter student ID: ");
    if (s.id <= 0 || findStudent(s.id) != -1) {
        printf("Invalid or duplicate student ID.\n");
        return;
    }

    readLine("Enter student name: ", s.name, sizeof(s.name));
    if (strlen(s.name) == 0) {
        printf("Student name cannot be empty.\n");
        return;
    }

    students[studentCount++] = s;
    printf("Student added successfully.\n");
}

/* ---------- 1. Attendance Management: Alveera ---------- */

void markAttendance(void) {
    Attendance a;
    int i, choice;

    if (attendanceCount >= MAX_RECORDS) {
        printf("Attendance record limit reached.\n");
        return;
    }

    a.studentId = readInt("Enter student ID: ");
    if (findStudent(a.studentId) == -1) {
        printf("Student ID does not exist. Add the student first.\n");
        return;
    }

    readLine("Enter date (for example DD-MM-YYYY): ",
             a.date, sizeof(a.date));
    if (strlen(a.date) == 0) {
        printf("Date cannot be empty.\n");
        return;
    }

    for (i = 0; i < attendanceCount; i++) {
        if (attendanceRecords[i].studentId == a.studentId &&
            strcmp(attendanceRecords[i].date, a.date) == 0) {
            printf("Attendance for this student and date already exists.\n");
            return;
        }
    }

    printf("1. Present\n2. Absent\n");
    choice = readInt("Enter attendance status: ");

    if (choice == 1) {
        strcpy(a.status, "Present");
    } else if (choice == 2) {
        strcpy(a.status, "Absent");
    } else {
        printf("Invalid attendance status.\n");
        return;
    }

    attendanceRecords[attendanceCount++] = a;
    printf("Attendance marked successfully.\n");
}

void viewAttendance(void) {
    int i, pos;

    if (attendanceCount == 0) {
        printf("No attendance records found.\n");
        return;
    }

    printf("\n--- ATTENDANCE RECORDS ---\n");
    for (i = 0; i < attendanceCount; i++) {
        pos = findStudent(attendanceRecords[i].studentId);

        printf("\nStudent ID: %d", attendanceRecords[i].studentId);
        if (pos != -1) {
            printf("\nStudent Name: %s", students[pos].name);
        }
        printf("\nDate: %s\nStatus: %s\n",
               attendanceRecords[i].date,
               attendanceRecords[i].status);
    }
}

void attendanceManagement(void) {
    int choice;

    do {
        printf("\n===== CAMPUSCORE: ATTENDANCE MANAGEMENT =====\n");
        printf("1. Mark Attendance\n");
        printf("2. View Attendance Records\n");
        printf("3. Return to Main Menu\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: markAttendance(); break;
            case 2: viewAttendance(); break;
            case 3: printf("Returning to main menu...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 3);
}

/* ---------- 2. Examination Management: Alveera ---------- */

void addExamResult(void) {
    Exam e;

    if (examCount >= MAX_RECORDS) {
        printf("Examination record limit reached.\n");
        return;
    }

    e.studentId = readInt("Enter student ID: ");
    if (findStudent(e.studentId) == -1) {
        printf("Student ID does not exist. Add the student first.\n");
        return;
    }

    readLine("Enter subject name: ", e.subject, sizeof(e.subject));
    if (strlen(e.subject) == 0) {
        printf("Subject cannot be empty.\n");
        return;
    }

    e.totalMarks = readFloat("Enter total marks: ");
    e.marks = readFloat("Enter obtained marks: ");

    if (e.totalMarks <= 0 || e.marks < 0 || e.marks > e.totalMarks) {
        printf("Invalid marks. Result was not added.\n");
        return;
    }

    exams[examCount++] = e;
    printf("Examination result added successfully.\n");
}

void viewExamResults(void) {
    int i, pos;
    float percentage;

    if (examCount == 0) {
        printf("No examination results found.\n");
        return;
    }

    printf("\n--- EXAMINATION RESULTS ---\n");
    for (i = 0; i < examCount; i++) {
        pos = findStudent(exams[i].studentId);
        percentage = (exams[i].marks / exams[i].totalMarks) * 100.0f;

        printf("\nStudent ID: %d", exams[i].studentId);
        if (pos != -1) {
            printf("\nStudent Name: %s", students[pos].name);
        }

        printf("\nSubject: %s\nObtained Marks: %.2f / %.2f",
               exams[i].subject, exams[i].marks, exams[i].totalMarks);
        printf("\nPercentage: %.2f%%\nResult: %s\n",
               percentage, percentage >= 40.0f ? "Pass" : "Fail");
    }
}

void searchExamResult(void) {
    int id = readInt("Enter student ID: ");
    int i, found = 0;
    float percentage;

    for (i = 0; i < examCount; i++) {
        if (exams[i].studentId == id) {
            percentage = (exams[i].marks / exams[i].totalMarks) * 100.0f;

            printf("\nSubject: %s\nMarks: %.2f / %.2f\nPercentage: %.2f%%\n",
                   exams[i].subject, exams[i].marks,
                   exams[i].totalMarks, percentage);
            printf("Result: %s\n",
                   percentage >= 40.0f ? "Pass" : "Fail");
            found = 1;
        }
    }

    if (!found) {
        printf("No examination result found for this student ID.\n");
    }
}

void examinationManagement(void) {
    int choice;

    do {
        printf("\n===== CAMPUSCORE: EXAMINATION MANAGEMENT =====\n");
        printf("1. Add Examination Result\n");
        printf("2. View All Results\n");
        printf("3. Search Results by Student ID\n");
        printf("4. Return to Main Menu\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: addExamResult(); break;
            case 2: viewExamResults(); break;
            case 3: searchExamResult(); break;
            case 4: printf("Returning to main menu...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 4);
}

/* ---------- Standalone main menu ---------- */

int main(void) {
    int choice;

    do {
        printf("\n============================================\n");
        printf("              CAMPUSCORE\n");
        printf("   ATTENDANCE & EXAMINATION MANAGEMENT\n");
        printf("============================================\n");
        printf("1. Add Student (for testing)\n");
        printf("2. Attendance Management\n");
        printf("3. Examination Management\n");
        printf("4. Exit\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: addStudentForTesting(); break;
            case 2: attendanceManagement(); break;
            case 3: examinationManagement(); break;
            case 4: printf("Exiting CampusCore module...\n"); break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}
