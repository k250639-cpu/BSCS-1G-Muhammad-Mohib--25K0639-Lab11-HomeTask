#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 50

typedef struct {
    char name[50];
    int roll;
    int marks[3];
    float percentage;
    char grade[3];
} Student;

void calPercentGrade(Student *s) {
    int sum = (*s).marks[0] + (*s).marks[1] + (*s).marks[2];
    (*s).percentage = sum / 3.0;
    if ((*s).percentage >= 90)
        strcpy((*s).grade, "A+");
    else if ((*s).percentage >= 80)
        strcpy((*s).grade, "A");
    else if ((*s).percentage >= 70)
        strcpy((*s).grade, "B+");
    else if ((*s).percentage >= 60)
        strcpy((*s).grade, "B");
    else if ((*s).percentage >= 50)
        strcpy((*s).grade, "C");
    else
        strcpy((*s).grade, "F");
}

void inputStudent(Student *s) {
    printf("Enter name: ");
    scanf(" %[^\n]s", (*s).name);
    printf("Enter roll number: ");
    scanf("%d", &(*s).roll);
    for (int i = 0; i < 3; i++) {
        do {
            printf("Enter marks for subject %d (0-100): ", i + 1);
            scanf("%d", &(*s).marks[i]);
            if ((*s).marks[i] < 0 || (*s).marks[i] > 100)
                printf("Invalid marks. Try again.\n");
        } while ((*s).marks[i] < 0 || (*s).marks[i] > 100);
    }
    calPercentGrade(s);
}

void displayStudent(Student s) {
    printf("\nName: %s\nRoll: %d\nMarks: %d %d %d\nPercentage: %.2f\nGrade: %s\n", s.name, s.roll, s.marks[0], s.marks[1], s.marks[2], s.percentage, s.grade);
}

void searchByGrade(Student students[], int n, char grade[]) {
    printf("\nStudents with grade %s:\n", grade);
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (strcmp(students[i].grade, grade) == 0) {
            displayStudent(students[i]);
            found = 1;
        }
    }
    if (!found) printf("No student found with grade %s.\n", grade);
}

void searchByRoll(Student students[], int n, int roll) {
    for (int i = 0; i < n; i++) {
        if (students[i].roll == roll) {
            displayStudent(students[i]);
            return;
        }
    }
    printf("No student found with roll number %d.\n", roll);
}

void searchByName(Student students[], int n, char name[]) {
    for (int i = 0; i < n; i++) {
        if (strcmp(students[i].name, name) == 0) {
            displayStudent(students[i]);
            return;
        }
    }
    printf("No student found with name %s.\n", name);
}

float calClassAverage(Student students[], int n) {
    float total = 0;
    for (int i = 0; i < n; i++)
        total += students[i].percentage;
    return (total / n);
}

void displayAboveBelowAverage(Student students[], int n, float avg) {
    printf("\nStudents above average (%.2f):\n", avg);
    for (int i = 0; i < n; i++) {
        if (students[i].percentage > avg)
            displayStudent(students[i]);
    }
    printf("\nStudents below average (%.2f):\n", avg);
    for (int i = 0; i < n; i++) {
        if (students[i].percentage < avg)
            displayStudent(students[i]);
    }
}

void sortByPercent(Student students[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = i+1; j < n; j++) {
            if (students[i].percentage < students[j].percentage) {
                Student temp = students[i];
                students[i] = students[j];
                students[j] = temp;
            }
        }
    }
}

int main() {
    Student students[MAX_STUDENTS];
    int n, choice;
    printf("Enter number of students: ");
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("\n--- Student %d ---\n", i + 1);
        inputStudent(&students[i]);
    }
    do {
        printf("\nMenu:\n");
        printf("1. Display all students\n");
        printf("2. Find students by grade\n");
        printf("3. Search by roll number\n");
        printf("4. Search by name\n");
        printf("5. Display class average and above/below average\n");
        printf("6. Display students by rank\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                for (int i = 0; i < n; i++)
                    displayStudent(students[i]);
                break;
            case 2: {
                char g[3];
                printf("Enter grade (A+, A, B+, B, C, F): ");
                scanf("%s", g);
                searchByGrade(students, n, g);
                break;
            }
            case 3: {
                int r;
                printf("Enter roll number: ");
                scanf("%d", &r);
                searchByRoll(students, n, r);
                break;
            }
            case 4: {
                char name[50];
                printf("Enter name: ");
                scanf(" %[^\n]s", name);
                searchByName(students, n, name);
                break;
            }
            case 5: {
                float avg = calClassAverage(students, n);
                printf("Class Average: %.2f\n", avg);
                displayAboveBelowAverage(students, n, avg);
                break;
            }
            case 6:
                sortByPercent(students, n);
                printf("\nStudents by rank:\n");
                for (int i = 0; i < n; i++) {
                    printf("Rank %d: %s (%.2f%%)\n", i + 1, students[i].name, students[i].percentage);
                }
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while(choice != 0);
    return 0;
}
