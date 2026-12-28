/*
 * SCHOOL MANAGEMENT SYSTEM
 * Integrated group project - Programming Fundamentals (C)
 *
 * Modules:
 * 1. Student Management       - Sherilyn
 * 2. Teacher Management       - Lata
 * 3. Attendance Management    - Alveera
 * 4. Examination Management   - Alveera
 * 5. Fee Management           - Integrated fee module
 *
 * Features use structures, arrays, functions, loops and switch statements.
 * Records are stored in memory while the program is running.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LEN 50
#define TEXT_LEN 50

typedef struct {
    int id;
    char name[NAME_LEN];
    int age;
    char studentClass[TEXT_LEN];
} Student;

typedef struct {
    int id;
    char name[NAME_LEN];
    char subject[TEXT_LEN];
} Teacher;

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

typedef struct {
    int studentId;
    char studentName[NAME_LEN];
    float totalFee;
    float paidFee;
} Fee;

Student students[MAX_RECORDS];
Teacher teachers[MAX_RECORDS];
Attendance attendanceRecords[MAX_RECORDS];
Exam exams[MAX_RECORDS];
Fee fees[MAX_RECORDS];

int studentCount = 0;
int teacherCount = 0;
int attendanceCount = 0;
int examCount = 0;
int feeCount = 0;

/* ---------- General input helpers ---------- */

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

/* ---------- Search helper functions ---------- */

int findStudent(int id) {
    int i;
    for (i = 0; i < studentCount; i++) {
        if (students[i].id == id) return i;
    }
    return -1;
}

int findTeacher(int id) {
    int i;
    for (i = 0; i < teacherCount; i++) {
        if (teachers[i].id == id) return i;
    }
    return -1;
}

/* ---------- 1. Student Management: Sherilyn ---------- */

void addStudent(void) {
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
    s.age = readInt("Enter student age: ");
    readLine("Enter student class: ", s.studentClass, sizeof(s.studentClass));

    if (strlen(s.name) == 0 || strlen(s.studentClass) == 0 || s.age <= 0) {
        printf("Invalid student information. Record was not added.\n");
        return;
    }

    students[studentCount++] = s;
    printf("Student added successfully.\n");
}

void viewStudents(void) {
    int i;

    if (studentCount == 0) {
        printf("No student records found.\n");
        return;
    }

    printf("\n--- ALL STUDENTS ---\n");
    for (i = 0; i < studentCount; i++) {
        printf("\nID: %d\nName: %s\nAge: %d\nClass: %s\n",
               students[i].id, students[i].name,
               students[i].age, students[i].studentClass);
    }
}

void searchStudent(void) {
    int id = readInt("Enter student ID to search: ");
    int pos = findStudent(id);

    if (pos == -1) {
        printf("Student not found.\n");
        return;
    }

    printf("\nStudent found:\nID: %d\nName: %s\nAge: %d\nClass: %s\n",
           students[pos].id, students[pos].name,
           students[pos].age, students[pos].studentClass);
}

void updateStudent(void) {
    int id = readInt("Enter student ID to update: ");
    int pos = findStudent(id);
    int age;
    char name[NAME_LEN], studentClass[TEXT_LEN];

    if (pos == -1) {
        printf("Student not found.\n");
        return;
    }

    readLine("Enter new student name: ", name, sizeof(name));
    age = readInt("Enter new student age: ");
    readLine("Enter new student class: ", studentClass, sizeof(studentClass));

    if (strlen(name) == 0 || strlen(studentClass) == 0 || age <= 0) {
        printf("Invalid information. Student was not updated.\n");
        return;
    }

    strcpy(students[pos].name, name);
    students[pos].age = age;
    strcpy(students[pos].studentClass, studentClass);
    printf("Student record updated successfully.\n");
}

void studentManagement(void) {
    int choice;
    do {
        printf("\n===== STUDENT MANAGEMENT =====\n");
        printf("1. Add Student\n2. View All Students\n");
        printf("3. Search Student by ID\n4. Update Student\n");
        printf("5. Return to Main Menu\n");
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: printf("Returning to main menu...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 5);
}

/* ---------- 2. Teacher Management: Lata ---------- */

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
        printf("\n===== TEACHER MANAGEMENT =====\n");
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

/* ---------- 3. Attendance Management: Alveera ---------- */

void markAttendance(void) {
    Attendance a;
    int i;

    if (attendanceCount >= MAX_RECORDS) {
        printf("Attendance record limit reached.\n");
        return;
    }

    a.studentId = readInt("Enter student ID: ");
    if (findStudent(a.studentId) == -1) {
        printf("Student ID does not exist. Add the student first.\n");
        return;
    }

    readLine("Enter date (for example DD-MM-YYYY): ", a.date, sizeof(a.date));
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
    i = readInt("Enter attendance status: ");
    if (i == 1) {
        strcpy(a.status, "Present");
    } else if (i == 2) {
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
        if (pos != -1) printf("\nStudent Name: %s", students[pos].name);
        printf("\nDate: %s\nStatus: %s\n",
               attendanceRecords[i].date, attendanceRecords[i].status);
    }
}

void attendanceManagement(void) {
    int choice;
    do {
        printf("\n===== ATTENDANCE MANAGEMENT =====\n");
        printf("1. Mark Attendance\n2. View Attendance Records\n");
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

/* ---------- 4. Examination Management: Alveera ---------- */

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
        if (pos != -1) printf("\nStudent Name: %s", students[pos].name);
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
            printf("Result: %s\n", percentage >= 40.0f ? "Pass" : "Fail");
            found = 1;
        }
    }

    if (!found) printf("No examination result found for this student ID.\n");
}

void examinationManagement(void) {
    int choice;
    do {
        printf("\n===== EXAMINATION MANAGEMENT =====\n");
        printf("1. Add Examination Result\n2. View All Results\n");
        printf("3. Search Results by Student ID\n4. Return to Main Menu\n");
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

/* ---------- 5. Fee Management ---------- */

void addFeeRecord(void) {
    Fee f;

    if (feeCount >= MAX_RECORDS) {
        printf("Fee record limit reached.\n");
        return;
    }

    f.studentId = readInt("Enter student ID: ");
    if (findStudent(f.studentId) == -1) {
        printf("Student ID does not exist. Add the student first.\n");
        return;
    }

    if (feeCount > 0) {
        int i;
        for (i = 0; i < feeCount; i++) {
            if (fees[i].studentId == f.studentId) {
                printf("A fee record already exists for this student.\n");
                return;
            }
        }
    }

    strcpy(f.studentName, students[findStudent(f.studentId)].name);
    f.totalFee = readFloat("Enter total fee: ");
    f.paidFee = readFloat("Enter amount already paid: ");

    if (f.totalFee <= 0 || f.paidFee < 0 || f.paidFee > f.totalFee) {
        printf("Invalid fee information. Record was not added.\n");
        return;
    }

    fees[feeCount++] = f;
    printf("Fee record added successfully.\n");
}

void displayFee(int index) {
    float remaining = fees[index].totalFee - fees[index].paidFee;

    printf("\nStudent ID: %d\nStudent Name: %s\n",
           fees[index].studentId, fees[index].studentName);
    printf("Total Fee: %.2f\nPaid Fee: %.2f\nRemaining Fee: %.2f\n",
           fees[index].totalFee, fees[index].paidFee, remaining);

    if (remaining == 0.0f) printf("Status: Fully Paid\n");
    else if (fees[index].paidFee == 0.0f) printf("Status: Unpaid\n");
    else printf("Status: Partially Paid\n");
}

void viewFeeRecords(void) {
    int i;

    if (feeCount == 0) {
        printf("No fee records found.\n");
        return;
    }

    printf("\n--- FEE RECORDS ---\n");
    for (i = 0; i < feeCount; i++) displayFee(i);
}

void searchFeeRecord(void) {
    int id = readInt("Enter student ID: ");
    int i;

    for (i = 0; i < feeCount; i++) {
        if (fees[i].studentId == id) {
            displayFee(i);
            return;
        }
    }

    printf("Fee record not found.\n");
}

void updateFeePayment(void) {
    int id = readInt("Enter student ID: ");
    int i;
    float payment, remaining;

    for (i = 0; i < feeCount; i++) {
        if (fees[i].studentId == id) {
            remaining = fees[i].totalFee - fees[i].paidFee;
            printf("Remaining fee: %.2f\n", remaining);
            payment = readFloat("Enter additional payment: ");

            if (payment <= 0 || payment > remaining) {
                printf("Invalid payment amount.\n");
                return;
            }

            fees[i].paidFee += payment;
            printf("Payment updated successfully.\n");
            displayFee(i);
            return;
        }
    }

    printf("Fee record not found.\n");
}

void feeManagement(void) {
    int choice;
    do {
        printf("\n===== FEE MANAGEMENT =====\n");
        printf("1. Add Fee Record\n2. View Fee Records\n");
        printf("3. Search Fee Record\n4. Update Fee Payment\n");
        printf("5. Return to Main Menu\n");
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: addFeeRecord(); break;
            case 2: viewFeeRecords(); break;
            case 3: searchFeeRecord(); break;
            case 4: updateFeePayment(); break;
            case 5: printf("Returning to main menu...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 5);
}

/* ---------- Main Menu ---------- */

int main(void) {
    int choice;

    do {
        printf("\n====================================\n");
        printf("       SCHOOL MANAGEMENT SYSTEM\n");
        printf("====================================\n");
        printf("1. Student Management\n");
        printf("2. Teacher Management\n");
        printf("3. Attendance Management\n");
        printf("4. Examination Management\n");
        printf("5. Fee Management\n");
        printf("6. Exit\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: studentManagement(); break;
            case 2: teacherManagement(); break;
            case 3: attendanceManagement(); break;
            case 4: examinationManagement(); break;
            case 5: feeManagement(); break;
            case 6: printf("Thank you for using the School Management System.\n"); break;
            default: printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}
