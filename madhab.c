#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "students.dat"

// Define Student structure
typedef struct {
    int id;
    char name[50];
    float gpa;
} Student;

// Function prototypes
void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();

int main() {
    int choice;

    while (1) {
        printf("\n=== STUDENT MANAGEMENT SYSTEM ===\n");
        printf("1. Add Student Record\n");
        printf("2. Display All Records\n");
        printf("3. Search Student Record\n");
        printf("4. Update Student Record\n");
        printf("5. Delete Student Record\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6:
                printf("Exiting system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

// 1. Add a new student record to the file
void addStudent() {
    FILE *fp = fopen(FILE_NAME, "ab");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    Student s;
    printf("Enter Student ID: ");
    scanf("%d", &s.id);
    getchar(); // Clear newline character from buffer
    printf("Enter Name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = 0; // Remove trailing newline
    printf("Enter GPA: ");
    scanf("%f", &s.gpa);

    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);
    printf("Record added successfully!\n");
}

// 2. Display all student records from the file
void displayStudents() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    Student s;
    printf("\n%-10s %-30s %-5s\n", "ID", "Name", "GPA");
    printf("---------------------------------------------\n");
    while (fread(&s, sizeof(Student), 1, fp)) {
        printf("%-10d %-30s %-5.2f\n", s.id, s.name, s.gpa);
    }
    fclose(fp);
}

// 3. Search for a student record by ID
void searchStudent() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    int searchId, found = 0;
    printf("Enter Student ID to search: ");
    scanf("%d", &searchId);

    Student s;
    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.id == searchId) {
            printf("\nRecord Found:\n");
            printf("ID: %d\n", s.id);
            printf("Name: %s\n", s.name);
            printf("GPA: %.2f\n", s.gpa);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Student with ID %d not found.\n", searchId);
    }
    fclose(fp);
}

// 4. Update an existing student record by ID
void updateStudent() {
    FILE *fp = fopen(FILE_NAME, "rb+");
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    int updateId, found = 0;
    printf("Enter Student ID to update: ");
    scanf("%d", &updateId);

    Student s;
    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.id == updateId) {
            found = 1;
            printf("Enter New Name: ");
            getchar();
            fgets(s.name, sizeof(s.name), stdin);
            s.name[strcspn(s.name, "\n")] = 0;
            printf("Enter New GPA: ");
            scanf("%f", &s.gpa);

            // Move file pointer back to overwrite the current record
            fseek(fp, -sizeof(Student), SEEK_CUR);
            fwrite(&s, sizeof(Student), 1, fp);
            printf("Record updated successfully!\n");
            break;
        }
    }
    if (!found) {
        printf("Student with ID %d not found.\n", updateId);
    }
    fclose(fp);
}

// 5. Delete a student record by ID
void deleteStudent() {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL) {
        printf("No records found.\n");
        return;
    }

    FILE *tempFp = fopen("temp.dat", "wb");
    if (tempFp == NULL) {
        printf("Error creating temporary file!\n");
        fclose(fp);
        return;
    }

    int deleteId, found = 0;
    printf("Enter Student ID to delete: ");
    scanf("%d", &deleteId);

    Student s;
    while (fread(&s, sizeof(Student), 1, fp)) {
        if (s.id == deleteId) {
            found = 1; // Skip writing this record to exclude it
        } else {
            fwrite(&s, sizeof(Student), 1, tempFp);
        }
    }

    fclose(fp);
    fclose(tempFp);

    if (found) {
        remove(FILE_NAME);
        rename("temp.dat", FILE_NAME);
        printf("Record deleted successfully!\n");
    } else {
        remove("temp.dat");
        printf("Student with ID %d not found.\n", deleteId);
    }
}
