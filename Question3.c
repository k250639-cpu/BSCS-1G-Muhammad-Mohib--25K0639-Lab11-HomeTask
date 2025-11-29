#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_EMPLOYEES 50

typedef struct {
    int empID;
    char name[50];
    char department[20];
    char designation[20];
    float salary;
    int joinDay, joinMonth, joinYear;
    char phone[15];
    char email[50];
} Employee;

int calculateExperience(Employee *e) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    int years = tm.tm_year + 1900 - (*e).joinYear;
    if ((tm.tm_mon + 1 < (*e).joinMonth) || ((tm.tm_mon + 1 == (*e).joinMonth) && (tm.tm_mday < (*e).joinDay)))
        years--;
    if (years < 0) years = 0;
    return years;
}

void inputEmployee(Employee *e) {
    printf("Enter Employee ID: ");
    scanf("%d", &(*e).empID);
    printf("Enter Name: ");
    scanf(" %[^\n]", (*e).name);
    int deptChoice;
    printf("Select Department: 1.IT 2.HR 3.Finance 4.Marketing 5.Operations: ");
    scanf("%d", &deptChoice);
    switch(deptChoice){
        case 1: strcpy((*e).department,"IT"); break;
        case 2: strcpy((*e).department,"HR"); break;
        case 3: strcpy((*e).department,"Finance"); break;
        case 4: strcpy((*e).department,"Marketing"); break;
        case 5: strcpy((*e).department,"Operations"); break;
        default: strcpy((*e).department,"Unknown");
    }
    int desigChoice;
    printf("Select Designation: 1.Intern 2.Junior 3.Senior 4.Manager 5.Director: ");
    scanf("%d", &desigChoice);
    switch(desigChoice){
        case 1: strcpy((*e).designation,"Intern"); break;
        case 2: strcpy((*e).designation,"Junior"); break;
        case 3: strcpy((*e).designation,"Senior"); break;
        case 4: strcpy((*e).designation,"Manager"); break;
        case 5: strcpy((*e).designation,"Director"); break;
        default: strcpy((*e).designation,"Unknown");
    }
    printf("Enter Salary: ");
    scanf("%f", &(*e).salary);
    printf("Enter Date of Joining (DD MM YYYY): ");
    scanf("%d %d %d", &(*e).joinDay, &(*e).joinMonth, &(*e).joinYear);
    printf("Enter Phone Number: ");
    scanf(" %[^\n]", (*e).phone);
    printf("Enter Email: ");
    scanf(" %[^\n]", (*e).email);
}

void displayEmployee(Employee *e) {
    printf("\nID: %d\nName: %s\nDepartment: %s\nDesignation: %s\nSalary: %.2f\n", 
           (*e).empID, (*e).name, (*e).department, (*e).designation, (*e).salary);
    printf("Date of Joining: %02d-%02d-%04d\nPhone: %s\nEmail: %s\nYears of Experience: %d\n", 
           (*e).joinDay, (*e).joinMonth, (*e).joinYear, (*e).phone, (*e).email, calculateExperience(e));
}

void departmentSalaryStats(Employee employees[], int n) {
    char departments[5][20] = {"IT","HR","Finance","Marketing","Operations"};
    for(int d=0; d<5; d++){
        float total = 0; int count = 0;
        for(int i=0;i<n;i++){
            if(strcmp(employees[i].department,departments[d])==0){
                total += employees[i].salary;
                count++;
            }
        }
        if(count>0)
            printf("Department: %s, Average Salary: %.2f, Employees: %d\n", departments[d], total/count, count);
    }
}

void applyAppraisal(Employee *e, float performancePercent) {
    float increment = (*e).salary * performancePercent / 100.0;
    (*e).salary += increment;
    printf("Salary updated to %.2f after %.2f%% appraisal\n", (*e).salary, performancePercent);
}

void searchByDepartment(Employee employees[], int n, char dept[]) {
    for(int i=0;i<n;i++){
        if(strcmp(employees[i].department, dept)==0)
            displayEmployee(&employees[i]);
    }
}

void searchByDesignation(Employee employees[], int n, char desig[]) {
    for(int i=0;i<n;i++){
        if(strcmp(employees[i].designation, desig)==0)
            displayEmployee(&employees[i]);
    }
}

void searchByExperience(Employee employees[], int n, int years) {
    for(int i=0;i<n;i++){
        if(calculateExperience(&employees[i]) >= years)
            displayEmployee(&employees[i]);
    }
}

void promotionEligibility(Employee employees[], int n) {
    for(int i=0;i<n;i++){
        if(calculateExperience(&employees[i]) > 3)
            displayEmployee(&employees[i]);
    }
}

int main() {
    Employee employees[MAX_EMPLOYEES];
    int n, choice;
    printf("Enter number of employees: ");
    scanf("%d",&n);
    if(n > MAX_EMPLOYEES) n = MAX_EMPLOYEES;
    for(int i=0;i<n;i++){
        printf("\n--- Employee %d ---\n", i+1);
        inputEmployee(&employees[i]);
    }
    do {
        printf("\nMenu:\n");
        printf("1. Display all employees\n");
        printf("2. Department-wise salary stats\n");
        printf("3. Apply appraisal\n");
        printf("4. Search by department\n");
        printf("5. Search by designation\n");
        printf("6. Search by experience\n");
        printf("7. Promotion eligibility\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                for(int i=0;i<n;i++)
                    displayEmployee(&employees[i]);
                break;
            case 2:
                departmentSalaryStats(employees, n);
                break;
            case 3: {
                int empID; float perf;
                printf("Enter Employee ID: "); scanf("%d",&empID);
                printf("Enter performance percentage for appraisal (5-15): "); scanf("%f",&perf);
                for(int i=0;i<n;i++){
                    if(employees[i].empID == empID){
                        applyAppraisal(&employees[i], perf); break;
                    }
                }
                break;
            }
            case 4: {
                char dept[20]; printf("Enter Department: "); 
                scanf(" %[^\n]", dept);
                searchByDepartment(employees, n, dept);
                break;
            }
            case 5: {
                char desig[20]; printf("Enter Designation: "); scanf(" %[^\n]", desig);
                searchByDesignation(employees, n, desig);
                break;
            }
            case 6: {
                int yrs; printf("Enter minimum experience in years: "); scanf("%d",&yrs);
                searchByExperience(employees, n, yrs);
                break;
            }
            case 7:
                promotionEligibility(employees, n);
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while(choice != 0);
    return 0;
}
