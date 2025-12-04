#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char name[100];
    char batch[20];            // CS, SE, Cyber Security, AI
    char membershipType[10];   // IEEE / ACM
    char regDate[11];          // YYYY-MM-DD
    char dob[11];              // YYYY-MM-DD
    char interest[10];         // IEEE/ACM/Both
} Student;

// Global dynamic array for in-memory operations
Student *students = NULL;
int studentCount = 0;

// Load database from file
void loadDatabase(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) return; // file may not exist initially

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    studentCount = size / sizeof(Student);
    if (studentCount > 0) {
        students = (Student*)malloc(studentCount * sizeof(Student));
        fread(students, sizeof(Student), studentCount, fp);
    }
    fclose(fp);
}

// Save database to file
void saveDatabase(const char *filename) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        printf("Error: Cannot open file for writing.\n");
        return;
    }
    fwrite(students, sizeof(Student), studentCount, fp);
    fclose(fp);
}

// Add a new student
void addStudent(Student s, const char *filename) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == s.id) {
            printf("Error: Student ID already exists.\n");
            return;
        }
    }
    students = realloc(students, (studentCount + 1) * sizeof(Student));
    students[studentCount] = s;
    studentCount++;

    FILE *fp = fopen(filename, "ab");
    if (!fp) {
        printf("Error: Cannot open file.\n");
        return;
    }
    fwrite(&s, sizeof(Student), 1, fp);
    fclose(fp);
    printf("Student added successfully.\n");
}

// Update student batch or membership
void updateStudent(int studentID, const char *filename) {
    int found = 0;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == studentID) {
            found = 1;
            printf("Enter new batch (CS/SE/Cyber Security/AI): ");
            scanf("%s", students[i].batch);
            printf("Enter new membership type (IEEE/ACM): ");
            scanf("%s", students[i].membershipType);
            break;
        }
    }
    if (!found) {
        printf("Student ID not found.\n");
        return;
    }
    saveDatabase(filename);
    printf("Student updated successfully.\n");
}

// Delete student
void deleteStudent(int studentID, const char *filename) {
    int found = 0;
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == studentID) {
            found = 1;
            for (int j = i; j < studentCount - 1; j++) {
                students[j] = students[j + 1];
            }
            studentCount--;
            students = realloc(students, studentCount * sizeof(Student));
            break;
        }
    }
    if (!found) {
        printf("Student ID not found.\n");
        return;
    }
    saveDatabase(filename);
    printf("Student deleted successfully.\n");
}

// Display all students
void displayAll() {
    if (studentCount == 0) {
        printf("No students registered.\n");
        return;
    }
    for (int i = 0; i < studentCount; i++) {
        printf("ID:%d Name:%s Batch:%s Type:%s Interest:%s Reg:%s DOB:%s\n",
               students[i].id, students[i].name, students[i].batch,
               students[i].membershipType, students[i].interest,
               students[i].regDate, students[i].dob);
    }
}

// Generate batch-wise report
void batchReport() {
    char batch[20];
    printf("Enter batch to report (CS/SE/Cyber Security/AI): ");
    scanf("%s", batch);
    int found = 0;
    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].batch, batch) == 0) {
            found = 1;
            printf("ID:%d Name:%s Type:%s Interest:%s\n",
                   students[i].id, students[i].name,
                   students[i].membershipType, students[i].interest);
        }
    }
    if (!found) printf("No students found in this batch.\n");
}

// Menu interface
void menu(const char *filename) {
    int choice;
    do {
        printf("\n--- IEEE / ACM Membership Registration ---\n");
        printf("1. Register Student\n2. Update Student\n3. Delete Student\n4. View All\n5. Batch Report\n6. Exit\nChoice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            Student s;
            printf("Enter ID: "); scanf("%d", &s.id);
            printf("Enter Full Name: "); getchar(); fgets(s.name, 100, stdin);
            s.name[strcspn(s.name, "\n")] = 0; // remove newline
            printf("Enter Batch: "); scanf("%s", s.batch);
            printf("Enter Membership Type: "); scanf("%s", s.membershipType);
            printf("Enter Registration Date YYYY-MM-DD: "); scanf("%s", s.regDate);
            printf("Enter DOB YYYY-MM-DD: "); scanf("%s", s.dob);
            printf("Enter Interest (IEEE/ACM/Both): "); scanf("%s", s.interest);
            addStudent(s, filename);
        } else if (choice == 2) {
            int id; printf("Enter Student ID to update: "); scanf("%d", &id);
            updateStudent(id, filename);
        } else if (choice == 3) {
            int id; printf("Enter Student ID to delete: "); scanf("%d", &id);
            deleteStudent(id, filename);
        } else if (choice == 4) {
            displayAll();
        } else if (choice == 5) {
            batchReport();
        }
    } while (choice != 6);
}

int main() {
    const char *filename = "members.dat";
    loadDatabase(filename);
    menu(filename);
    free(students);
    return 0;
}
