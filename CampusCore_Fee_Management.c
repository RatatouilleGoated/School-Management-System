/*
 * CAMPUSCORE - FEE MANAGEMENT MODULE
 * Standalone C module for the Programming Fundamentals semester project.
 *
 * Features:
 * 1. Add a fee record
 * 2. View all fee records
 * 3. Search a fee record by student ID
 * 4. Update a fee payment
 * 5. Calculate remaining fee and payment status
 *
 * Note: Records are stored in arrays and are available only while the
 * program is running. This standalone file does not use file/database storage.
 */

#include <stdio.h>
#include <string.h>

#define MAX_FEE_RECORDS 100
#define NAME_LENGTH 60

typedef struct {
    int studentID;
    char studentName[NAME_LENGTH];
    float totalFee;
    float paidAmount;
} FeeRecord;

FeeRecord feeRecords[MAX_FEE_RECORDS];
int feeRecordCount = 0;

void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard remaining input */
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

float readFloat(const char *prompt) {
    float value;
    int result;

    while (1) {
        printf("%s", prompt);
        result = scanf("%f", &value);
        clearInputBuffer();

        if (result == 1 && value >= 0.0f) {
            return value;
        }
        printf("Invalid amount. Please enter a non-negative number.\n");
    }
}

void readLine(const char *prompt, char *buffer, int size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int findFeeRecord(int studentID) {
    int i;

    for (i = 0; i < feeRecordCount; i++) {
        if (feeRecords[i].studentID == studentID) {
            return i;
        }
    }
    return -1;
}

float calculateRemainingFee(const FeeRecord *record) {
    float remaining = record->totalFee - record->paidAmount;
    return remaining > 0.0f ? remaining : 0.0f;
}

const char *getPaymentStatus(const FeeRecord *record) {
    if (record->paidAmount <= 0.0f) {
        return "Unpaid";
    } else if (record->paidAmount >= record->totalFee) {
        return "Paid";
    }
    return "Partially Paid";
}

void displayFeeRecord(const FeeRecord *record) {
    printf("\nStudent ID       : %d\n", record->studentID);
    printf("Student Name     : %s\n", record->studentName);
    printf("Total Fee        : %.2f\n", record->totalFee);
    printf("Amount Paid      : %.2f\n", record->paidAmount);
    printf("Remaining Fee    : %.2f\n", calculateRemainingFee(record));
    printf("Payment Status   : %s\n", getPaymentStatus(record));
}

void addFeeRecord(void) {
    FeeRecord newRecord;

    if (feeRecordCount >= MAX_FEE_RECORDS) {
        printf("\nFee record list is full.\n");
        return;
    }

    printf("\n========== ADD FEE RECORD ==========\n");
    newRecord.studentID = readInt("Enter student ID: ");

    if (findFeeRecord(newRecord.studentID) != -1) {
        printf("A fee record for this student ID already exists.\n");
        return;
    }

    readLine("Enter student name: ", newRecord.studentName, NAME_LENGTH);
    newRecord.totalFee = readFloat("Enter total fee amount: ");

    do {
        newRecord.paidAmount = readFloat("Enter amount already paid: ");
        if (newRecord.paidAmount > newRecord.totalFee) {
            printf("Paid amount cannot be greater than the total fee.\n");
        }
    } while (newRecord.paidAmount > newRecord.totalFee);

    feeRecords[feeRecordCount] = newRecord;
    feeRecordCount++;

    printf("\nFee record added successfully.\n");
    displayFeeRecord(&newRecord);
}

void viewFeeRecords(void) {
    int i;

    printf("\n========== ALL FEE RECORDS ==========\n");

    if (feeRecordCount == 0) {
        printf("No fee records are available.\n");
        return;
    }

    printf("%-10s %-22s %-12s %-12s %-12s %-16s\n",
           "Student ID", "Name", "Total Fee", "Paid", "Remaining", "Status");
    printf("------------------------------------------------------------------------------------------\n");

    for (i = 0; i < feeRecordCount; i++) {
        printf("%-10d %-22s %-12.2f %-12.2f %-12.2f %-16s\n",
               feeRecords[i].studentID,
               feeRecords[i].studentName,
               feeRecords[i].totalFee,
               feeRecords[i].paidAmount,
               calculateRemainingFee(&feeRecords[i]),
               getPaymentStatus(&feeRecords[i]));
    }
}

void searchFeeRecord(void) {
    int studentID;
    int index;

    printf("\n========== SEARCH FEE RECORD ==========\n");
    studentID = readInt("Enter student ID: ");
    index = findFeeRecord(studentID);

    if (index == -1) {
        printf("Fee record not found.\n");
        return;
    }

    printf("\nFee record found:\n");
    displayFeeRecord(&feeRecords[index]);
}

void updateFeePayment(void) {
    int studentID;
    int index;
    float payment;
    float remaining;

    printf("\n========== UPDATE FEE PAYMENT ==========\n");
    studentID = readInt("Enter student ID: ");
    index = findFeeRecord(studentID);

    if (index == -1) {
        printf("Fee record not found.\n");
        return;
    }

    remaining = calculateRemainingFee(&feeRecords[index]);

    if (remaining <= 0.0f) {
        printf("This student's fee is already fully paid.\n");
        displayFeeRecord(&feeRecords[index]);
        return;
    }

    printf("Current remaining fee: %.2f\n", remaining);
    payment = readFloat("Enter new payment amount: ");

    if (payment > remaining) {
        printf("Payment cannot exceed the remaining fee.\n");
        return;
    }

    feeRecords[index].paidAmount += payment;

    printf("\nPayment updated successfully.\n");
    displayFeeRecord(&feeRecords[index]);
}

void feeManagement(void) {
    int choice;

    do {
        printf("\n====================================\n");
        printf("        CAMPUSCORE - FEES           \n");
        printf("====================================\n");
        printf("1. Add Fee Record\n");
        printf("2. View All Fee Records\n");
        printf("3. Search Fee Record\n");
        printf("4. Update Fee Payment\n");
        printf("0. Back to Main Menu\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                addFeeRecord();
                break;
            case 2:
                viewFeeRecords();
                break;
            case 3:
                searchFeeRecord();
                break;
            case 4:
                updateFeePayment();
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
        printf("        CAMPUSCORE - FEES           \n");
        printf("====================================\n");
        printf("1. Fee Management\n");
        printf("0. Exit\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                feeManagement();
                break;
            case 0:
                printf("Exiting Fee Management.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}
