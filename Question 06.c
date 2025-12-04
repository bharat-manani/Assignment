#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 1000
#define MAX_NAME_LENGTH 100
#define FILENAME "members.dat"

typedef struct {
    int studentID;
    char fullName[MAX_NAME_LENGTH];
    char batch[20];
    char membershipType[10];
    char registrationDate[11];
    char dateOfBirth[11];
    char interest[10];
} Student;

Student* database = NULL;
int studentCount = 0;
int databaseCapacity = 0;

void initializeDatabase() {
    databaseCapacity = 10;
    database = (Student*)malloc(databaseCapacity * sizeof(Student));
    if (!database) {
        printf("Error: Memory allocation failed!\n");
        exit(1);
    }
    studentCount = 0;
}

void expandDatabase() {
    int newCapacity = databaseCapacity * 2;
    Student* newDatabase = (Student*)realloc(database, newCapacity * sizeof(Student));
    if (!newDatabase) {
        printf("Error: Failed to expand database!\n");
        return;
    }
    database = newDatabase;
    databaseCapacity = newCapacity;
}

int isStudentIDUnique(int id) {
	int i;
    for ( i= 0; i < studentCount; i++) {
        if (database[i].studentID == id) {
            return 0;
        }
    }
    return 1;
}

int isValidDate(const char* date) {
		int i;
    if (strlen(date) != 10) return 0;
    if (date[4] != '-' || date[7] != '-') return 0;
    
    for ( i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit(date[i])) return 0;
    }
    
    int year, month, day;
    sscanf(date, "%d-%d-%d", &year, &month, &day);
    
    if (year < 1900 || year > 2100) return 0;
    if (month < 1 || month > 12) return 0;
    if (day < 1 || day > 31) return 0;
    
    return 1;
}

int isValidBatch(const char* batch) {
		int i;
    const char* validBatches[] = {"CS", "SE", "Cyber Security", "AI"};
    for ( i = 0; i < 4; i++) {
        if (strcmp(batch, validBatches[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int isValidMembership(const char* membership) {
    return (strcmp(membership, "IEEE") == 0 || 
            strcmp(membership, "ACM") == 0 || 
            strcmp(membership, "Both") == 0);
}

void loadDatabase(const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("No existing database found. Creating new one.\n");
        return;
    }
    
    Student temp;
    while (fread(&temp, sizeof(Student), 1, file)) {
        if (studentCount >= databaseCapacity) {
            expandDatabase();
        }
        database[studentCount++] = temp;
    }
    
    fclose(file);
    printf("Loaded %d student records from %s\n", studentCount, filename);
}

void saveDatabase(const char* filename) {
		int i;
    FILE* file = fopen(filename, "wb");
    if (!file) {
        printf("Error: Could not open file for writing!\n");
        return;
    }
    
    for ( i = 0; i < studentCount; i++) {
        fwrite(&database[i], sizeof(Student), 1, file);
    }
    
    fclose(file);
    printf("Saved %d student records to %s\n", studentCount, filename);
}

void addStudent(Student s, const char* filename) {
    if (!isStudentIDUnique(s.studentID)) {
        printf("Error: Student ID %d already exists!\n", s.studentID);
        return;
    }
    
    if (studentCount >= databaseCapacity) {
        expandDatabase();
    }
    
    database[studentCount++] = s;
    
    FILE* file = fopen(filename, "ab");
    if (!file) {
        printf("Error: Could not open file for appending!\n");
        return;
    }
    
    fwrite(&s, sizeof(Student), 1, file);
    fclose(file);
    
    printf("Student added successfully!\n");
}

void updateStudent(int studentID) {
		int i;
    int found = -1;
    for ( i = 0; i < studentCount; i++) {
        if (database[i].studentID == studentID) {
            found = i;
            break;
        }
    }
    
    if (found == -1) {
        printf("Error: Student ID %d not found!\n", studentID);
        return;
    }
    
    printf("\nCurrent Information:\n");
    printf("Batch: %s\n", database[found].batch);
    printf("Membership Type: %s\n", database[found].membershipType);
    
    printf("\nEnter new batch (CS/SE/Cyber Security/AI): ");
    scanf("%s", database[found].batch);
    while (!isValidBatch(database[found].batch)) {
        printf("Invalid batch! Enter again (CS/SE/Cyber Security/AI): ");
        scanf("%s", database[found].batch);
    }
    
    printf("Enter new membership type (IEEE/ACM/Both): ");
    scanf("%s", database[found].membershipType);
    while (!isValidMembership(database[found].membershipType)) {
        printf("Invalid membership! Enter again (IEEE/ACM/Both): ");
        scanf("%s", database[found].membershipType);
    }
    
    printf("Student information updated successfully!\n");
}

void deleteStudent(int studentID) {
		int i;
    int found = -1;
    for ( i = 0; i < studentCount; i++) {
        if (database[i].studentID == studentID) {
            found = i;
            break;
        }
    }
    
    if (found == -1) {
        printf("Error: Student ID %d not found!\n", studentID);
        return;
    }
    
    for ( i = found; i < studentCount - 1; i++) {
        database[i] = database[i + 1];
    }
    
    studentCount--;
    
    printf("Student with ID %d deleted successfully!\n", studentID);
}

void displayAllStudents() {
		int i;
    if (studentCount == 0) {
        printf("No students in the database.\n");
        return;
    }
    
    printf("\n=== ALL REGISTERED STUDENTS ===\n");
    printf("\n");
    printf("| %-8s | %-25s | %-15s | %-10s | %-12s | %-12s | %-8s |\n", 
           "ID", "Name", "Batch", "Type", "Reg Date", "DOB", "Interest");
    printf("\n");
    
    for ( i = 0; i < studentCount; i++) {
        printf("| %-8d | %-25s | %-15s | %-10s | %-12s | %-12s | %-8s |\n",
               database[i].studentID,
               database[i].fullName,
               database[i].batch,
               database[i].membershipType,
               database[i].registrationDate,
               database[i].dateOfBirth,
               database[i].interest);
    }
    printf("================================================================================================================\n");
    printf("Total Students: %d\n", studentCount);
}

void generateBatchReport(const char* batch) {
		int i;
    if (!isValidBatch(batch)) {
        printf("Error: Invalid batch specified!\n");
        return;
    }
    
    printf("\n=== BATCH REPORT: %s ===\n", batch);
    printf("================================================================================================\n");
    printf("| %-8s | %-25s | %-10s | %-12s | %-8s |\n", 
           "ID", "Name", "Type", "Reg Date", "Interest");
    printf("================================================================================================\n");
    
    int count = 0;
    for ( i = 0; i < studentCount; i++) {
        if (strcmp(database[i].batch, batch) == 0) {
            printf("| %-8d | %-25s | %-10s | %-12s | %-8s |\n",
                   database[i].studentID,
                   database[i].fullName,
                   database[i].membershipType,
                   database[i].registrationDate,
                   database[i].interest);
            count++;
        }
    }
    
    printf("================================================================================================\n");
    printf("Total in %s batch: %d students\n", batch, count);
    
    printf("\n=== %s BATCH STATISTICS ===\n", batch);
    printf("IEEE Members: ");
    int ieeeCount = 0;
    for (i = 0; i < studentCount; i++) {
        if (strcmp(database[i].batch, batch) == 0 && 
            (strcmp(database[i].membershipType, "IEEE") == 0 || 
             strcmp(database[i].membershipType, "Both") == 0)) {
            ieeeCount++;
        }
    }
    printf("%d\n", ieeeCount);
    
    printf("ACM Members: ");
    int acmCount = 0;
    for ( i = 0; i < studentCount; i++) {
        if (strcmp(database[i].batch, batch) == 0 && 
            (strcmp(database[i].membershipType, "ACM") == 0 || 
             strcmp(database[i].membershipType, "Both") == 0)) {
            acmCount++;
        }
    }
    printf("%d\n", acmCount);
    
    printf("Both IEEE & ACM: ");
    int bothCount = 0;
    for (i = 0; i < studentCount; i++) {
        if (strcmp(database[i].batch, batch) == 0 && 
            strcmp(database[i].membershipType, "Both") == 0) {
            bothCount++;
        }
    }
    printf("%d\n", bothCount);
}

void registerNewStudent() {
    Student newStudent;
    
    printf("\n=== NEW STUDENT REGISTRATION ===\n");
    
    printf("Enter Student ID: ");
    scanf("%d", &newStudent.studentID);
    if (!isStudentIDUnique(newStudent.studentID)) {
        printf("Error: Student ID %d already exists!\n", newStudent.studentID);
        return;
    }
    
    getchar();
    printf("Enter Full Name: ");
    fgets(newStudent.fullName, MAX_NAME_LENGTH, stdin);
    newStudent.fullName[strcspn(newStudent.fullName, "\n")] = 0;
    
    printf("Enter Batch (CS/SE/Cyber Security/AI): ");
    scanf("%s", newStudent.batch);
    while (!isValidBatch(newStudent.batch)) {
        printf("Invalid batch! Enter again (CS/SE/Cyber Security/AI): ");
        scanf("%s", newStudent.batch);
    }
    
    printf("Enter Membership Type (IEEE/ACM/Both): ");
    scanf("%s", newStudent.membershipType);
    while (!isValidMembership(newStudent.membershipType)) {
        printf("Invalid membership! Enter again (IEEE/ACM/Both): ");
        scanf("%s", newStudent.membershipType);
    }
    
    printf("Enter Registration Date (YYYY-MM-DD): ");
    scanf("%s", newStudent.registrationDate);
    while (!isValidDate(newStudent.registrationDate)) {
        printf("Invalid date format! Enter again (YYYY-MM-DD): ");
        scanf("%s", newStudent.registrationDate);
    }
    
    printf("Enter Date of Birth (YYYY-MM-DD): ");
    scanf("%s", newStudent.dateOfBirth);
    while (!isValidDate(newStudent.dateOfBirth)) {
        printf("Invalid date format! Enter again (YYYY-MM-DD): ");
        scanf("%s", newStudent.dateOfBirth);
    }
    
    printf("Enter Interest (IEEE/ACM/Both): ");
    scanf("%s", newStudent.interest);
    while (!isValidMembership(newStudent.interest)) {
        printf("Invalid interest! Enter again (IEEE/ACM/Both): ");
        scanf("%s", newStudent.interest);
    }
    
    addStudent(newStudent, FILENAME);
}

void displayMenu() {
    printf("\n=== IEEE/ACM MEMBERSHIP REGISTRATION SYSTEM ===\n");
    printf("1. Register New Student\n");
    printf("2. Update Student Information\n");
    printf("3. Delete Student Registration\n");
    printf("4. View All Registrations\n");
    printf("5. Generate CS Batch Report\n");
    printf("6. Generate SE Batch Report\n");
    printf("7. Generate Cyber Security Batch Report\n");
    printf("8. Generate AI Batch Report\n");
    printf("9. Save Database\n");
    printf("10. Exit\n");
    printf("Enter your choice: ");
}

void cleanup() {
    if (database) {
        free(database);
    }
}

int main() {
    initializeDatabase();
    loadDatabase(FILENAME);
    
    int choice;
    int studentID;
    
    printf("Welcome to IEEE/ACM Membership Registration System\n");
    printf("Database loaded with %d students\n", studentCount);
    
    do {
        displayMenu();
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                registerNewStudent();
                break;
                
            case 2:
                printf("Enter Student ID to update: ");
                scanf("%d", &studentID);
                updateStudent(studentID);
                break;
                
            case 3:
                printf("Enter Student ID to delete: ");
                scanf("%d", &studentID);
                deleteStudent(studentID);
                break;
                
            case 4:
                displayAllStudents();
                break;
                
            case 5:
                generateBatchReport("CS");
                break;
                
            case 6:
                generateBatchReport("SE");
                break;
                
            case 7:
                generateBatchReport("Cyber Security");
                break;
                
            case 8:
                generateBatchReport("AI");
                break;
                
            case 9:
                saveDatabase(FILENAME);
                break;
                
            case 10:
                saveDatabase(FILENAME);
                printf("Database saved. Goodbye!\n");
                break;
                
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while(choice != 10);
    
    cleanup();
    return 0;
}
