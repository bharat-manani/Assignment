#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_EMPLOYEES 100
#define MAX_NAME_LENGTH 50
#define MAX_DESIGNATION_LENGTH 50

// Structure to hold employee information
struct Employee {
    int empID;
    char name[MAX_NAME_LENGTH];
    char designation[MAX_DESIGNATION_LENGTH];
    float salary;
};

// Function prototypes
void inputEmployees(struct Employee employees[], int n);
void displayEmployees(struct Employee employees[], int n);
void findHighestSalary(struct Employee employees[], int n);
void searchEmployee(struct Employee employees[], int n);
void giveBonus(struct Employee employees[], int n, float threshold, float bonusPercent);
void searchByID(struct Employee employees[], int n, int searchID);
void searchByName(struct Employee employees[], int n, char searchName[]);

int main() {
    struct Employee employees[MAX_EMPLOYEES];
    int n;
    int choice;
    
    printf("=== ABC Technologies - Employee Management System ===\n\n");
    
    // Input number of employees
    printf("Enter number of employees (max %d): ", MAX_EMPLOYEES);
    scanf("%d", &n);
    
    if (n <= 0 || n > MAX_EMPLOYEES) {
        printf("Invalid number of employees!\n");
        return 1;
    }
    
    // Input employee data
    inputEmployees(employees, n);
    
    // Menu-driven interface
    do {
        printf("\n\n=== MAIN MENU ===\n");
        printf("1. Display All Employees\n");
        printf("2. Find Employee with Highest Salary\n");
        printf("3. Search Employee\n");
        printf("4. Give Bonus to Employees Below Threshold\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                displayEmployees(employees, n);
                break;
            case 2:
                findHighestSalary(employees, n);
                break;
            case 3:
                searchEmployee(employees, n);
                break;
            case 4:
                {
                    float threshold, bonusPercent;
                    printf("\n--- Salary Bonus Module ---\n");
                    printf("Enter salary threshold: ?");
                    scanf("%f", &threshold);
                    printf("Enter bonus percentage (e.g., 10 for 10%%): ");
                    scanf("%f", &bonusPercent);
                    giveBonus(employees, n, threshold, bonusPercent);
                    printf("\nBonus applied successfully!\n");
                    printf("Updated records:\n");
                    displayEmployees(employees, n);
                }
                break;
            case 5:
                printf("\nThank you for using ABC Technologies Employee Management System!\n");
                break;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    } while(choice != 5);
    
    return 0;
}

// Function to input employee records
void inputEmployees(struct Employee employees[], int n) {
	int i;
    printf("\n=== Enter Employee Details ===\n");
    for(i = 0; i < n; i++) {
        printf("\n--- Employee %d ---\n", i + 1);
        
        printf("Enter Employee ID: ");
        scanf("%d", &employees[i].empID);
        getchar(); // Clear newline from buffer
        
        printf("Enter Name: ");
        fgets(employees[i].name, MAX_NAME_LENGTH, stdin);
        employees[i].name[strcspn(employees[i].name, "\n")] = '\0'; // Remove newline
        
        printf("Enter Designation: ");
        fgets(employees[i].designation, MAX_DESIGNATION_LENGTH, stdin);
        employees[i].designation[strcspn(employees[i].designation, "\n")] = '\0';
        
        printf("Enter Salary: ?");
        scanf("%f", &employees[i].salary);
    }
    printf("\nEmployee data entered successfully!\n");
}

// Function to display all employees in table format
void displayEmployees(struct Employee employees[], int n) {
    printf("\n=== EMPLOYEE RECORDS ===\n");
    printf("=====================================================================================\n");
    printf("%-10s %-20s %-25s %-15s\n", "ID", "Name", "Designation", "Salary");
    printf("=====================================================================================\n");
    int i;
    for( i = 0; i < n; i++) {
        printf("%-10d %-20s %-25s ?%-14.2f\n", 
               employees[i].empID, 
               employees[i].name, 
               employees[i].designation, 
               employees[i].salary);
    }
    printf("=====================================================================================\n");
    printf("Total Employees: %d\n", n);
}

// Function to find and display employee with highest salary
void findHighestSalary(struct Employee employees[], int n) {
    if(n <= 0) {
        printf("No employee records found!\n");
        return;
    }
    
    int maxIndex = 0;
    float maxSalary = employees[0].salary;
     int i;
    // Find employee with highest salary
    for( i = 1; i < n; i++) {
        if(employees[i].salary > maxSalary) {
            maxSalary = employees[i].salary;
            maxIndex = i;
        }
    }
    
    printf("\n=== EMPLOYEE WITH HIGHEST SALARY ===\n");
    printf("==========================================\n");
    printf("Employee ID: %d\n", employees[maxIndex].empID);
    printf("Name: %s\n", employees[maxIndex].name);
    printf("Designation: %s\n", employees[maxIndex].designation);
    printf("Salary: ?%.2f\n", employees[maxIndex].salary);
    printf("==========================================\n");
}

// Function to search employee by ID or Name
void searchEmployee(struct Employee employees[], int n) {
    int searchChoice;
    int searchID;
    char searchName[MAX_NAME_LENGTH];
    
    printf("\n=== SEARCH EMPLOYEE ===\n");
    printf("1. Search by Employee ID\n");
    printf("2. Search by Name\n");
    printf("3. Return to Main Menu\n");
    printf("Enter your choice: ");
    scanf("%d", &searchChoice);
    getchar(); // Clear newline
    
    switch(searchChoice) {
        case 1:
            printf("Enter Employee ID to search: ");
            scanf("%d", &searchID);
            searchByID(employees, n, searchID);
            break;
            
        case 2:
            printf("Enter Employee Name to search: ");
            fgets(searchName, MAX_NAME_LENGTH, stdin);
            searchName[strcspn(searchName, "\n")] = '\0';
            searchByName(employees, n, searchName);
            break;
            
        case 3:
            printf("Returning to main menu...\n");
            break;
            
        default:
            printf("Invalid choice! Returning to main menu.\n");
    }
}

// Function to search employee by ID
void searchByID(struct Employee employees[], int n, int searchID) {
    int found = 0;
    
    printf("\n=== SEARCH RESULTS FOR ID: %d ===\n", searchID);
    printf("==========================================\n");
     int i;
    for(i = 0; i < n; i++) {
        if(employees[i].empID == searchID) {
            printf("? Employee Found!\n\n");
            printf("Employee Details:\n");
            printf("------------------\n");
            printf("ID: %d\n", employees[i].empID);
            printf("Name: %s\n", employees[i].name);
            printf("Designation: %s\n", employees[i].designation);
            printf("Salary: ?%.2f\n", employees[i].salary);
            printf("------------------\n");
            found = 1;
            break;
        }
    }
    
    if(!found) {
        printf("? No employee found with ID: %d\n", searchID);
    }
    printf("==========================================\n");
}

// Function to search employee by Name (case-sensitive)
void searchByName(struct Employee employees[], int n, char searchName[]) {
    int found = 0;
    
    printf("\n=== SEARCH RESULTS FOR NAME: %s ===\n", searchName);
    printf("==========================================\n");
     int i;
    for( i = 0; i < n; i++) {
        if(strcmp(employees[i].name, searchName) == 0) {
            if(!found) {
                printf("? Employee Found!\n\n");
            }
            printf("Employee Details:\n");
            printf("------------------\n");
            printf("ID: %d\n", employees[i].empID);
            printf("Name: %s\n", employees[i].name);
            printf("Designation: %s\n", employees[i].designation);
            printf("Salary: ?%.2f\n", employees[i].salary);
            printf("------------------\n");
            found++;
        }
    }
    
    if(found == 0) {
        printf("? No employee found with name: %s\n", searchName);
    } else if(found > 1) {
        printf("\n?? Found %d employees with the same name.\n", found);
    }
    printf("==========================================\n");
}

// Function to give bonus to employees below a threshold
void giveBonus(struct Employee employees[], int n, float threshold, float bonusPercent) {
    int count = 0;
    float totalBonus = 0;
     int i;
    
    printf("\n=== APPLYING BONUS ===\n");
    printf("Threshold: ?%.2f\n", threshold);
    printf("Bonus Percentage: %.1f%%\n", bonusPercent);
    printf("==========================================\n");
    
    for( i = 0; i < n; i++) {
        if(employees[i].salary < threshold) {
            float bonusAmount = employees[i].salary * (bonusPercent / 100);
            float oldSalary = employees[i].salary;
            
            employees[i].salary += bonusAmount;
            totalBonus += bonusAmount;
            count++;
            
            printf("Employee: %s (ID: %d)\n", employees[i].name, employees[i].empID);
            printf("Old Salary: ?%.2f ? New Salary: ?%.2f\n", oldSalary, employees[i].salary);
            printf("Bonus Amount: ?%.2f\n", bonusAmount);
            printf("------------------------------------------\n");
        }
    }
    
    printf("\n=== BONUS SUMMARY ===\n");
    printf("Employees receiving bonus: %d\n", count);
    printf("Total bonus amount distributed: ?%.2f\n", totalBonus);
}

// Function to test with sample data
void testWithSampleData() {
    struct Employee employees[] = {
        {101, "John Smith", "Software Engineer", 55000},
        {102, "Sarah Johnson", "Senior Developer", 75000},
        {103, "Mike Brown", "Junior Developer", 45000},
        {104, "Lisa Wang", "Project Manager", 85000},
        {105, "David Lee", "QA Engineer", 48000},
        {106, "John Smith", "Team Lead", 65000}  // Duplicate name for testing
    };
    
    int n = 6;
    
    printf("\n\n=== TESTING WITH SAMPLE DATA ===\n");
    
    // Display all employees
    displayEmployees(employees, n);
    
    // Find highest salary
    findHighestSalary(employees, n);
    
    // Test search by ID
    printf("\n\n=== TESTING SEARCH BY ID ===\n");
    searchByID(employees, n, 103);  // Should find Mike Brown
    searchByID(employees, n, 999);  // Should not find
    
    // Test search by Name
    printf("\n\n=== TESTING SEARCH BY NAME ===\n");
    searchByName(employees, n, "John Smith");  // Should find 2 employees
    searchByName(employees, n, "Lisa Wang");   // Should find 1 employee
    searchByName(employees, n, "Unknown");     // Should not find
    
    // Test bonus function
    printf("\n\n=== TESTING BONUS FUNCTION ===\n");
    giveBonus(employees, n, 50000, 10);
}
