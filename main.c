#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char name[50];
    int rollNumber;
    float marks;
};

// ==========================================
//           OUR CUSTOM FUNCTIONS
// ==========================================

int addStudent(struct Student db[], int count) {
    printf("\nEnter student's first name: ");
    scanf("%49s", db[count].name);
    printf("Enter student's roll number: ");
    scanf("%d", &db[count].rollNumber);
    printf("Enter student's marks: ");
    scanf("%f", &db[count].marks);
    printf("Student added successfully!\n");
    return count + 1;
}

void displayStudents(struct Student db[], int count) {
    printf("\n--- Student Records ---\n");
    if (count == 0) {
        printf("No students in the system yet.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("Name: %s | Roll No: %d | Marks: %.2f",
               db[i].name, db[i].rollNumber, db[i].marks);
        if (db[i].marks > 40.0) {
            printf(" (PASSED)\n");
        } else {
            printf(" (FAILED)\n");
        }
    }
}

void modifyStudent(struct Student db[], int count) {
    if (count == 0) {
        printf("\nNo students to modify yet.\n");
        return;
    }
    int searchRoll;
    printf("\nEnter the roll number of the student you want to modify: ");
    scanf("%d", &searchRoll);
    for (int i = 0; i < count; i++) {
        if (db[i].rollNumber == searchRoll) {
            printf("Student found! Enter their new marks: ");
            scanf("%f", &db[i].marks);
            printf("Record updated successfully.\n");
            return;
        }
    }
    printf("Student with roll number %d not found.\n", searchRoll);
}

void saveToFile(struct Student db[], int count) {
    FILE *file = fopen("students.txt", "w");
    if (file == NULL) {
        printf("Error: Could not create the file!\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %d %.2f\n", db[i].name, db[i].rollNumber, db[i].marks);
    }
    fclose(file);
    printf("Records successfully saved to students.txt!\n");
}

void searchStudent(struct Student db[], int count) {
    if (count == 0) {
        printf("\nNo students in the system to search.\n");
        return;
    }
    int searchRoll;
    printf("\nEnter the roll number to search for: ");
    scanf("%d", &searchRoll);
    for (int i = 0; i < count; i++) {
        if (db[i].rollNumber == searchRoll) {
            printf("\n--- Student Found ---\n");
            printf("Name: %s\n", db[i].name);
            printf("Roll Number: %d\n", db[i].rollNumber);
            printf("Marks: %.2f", db[i].marks);
            if (db[i].marks > 40.0) {
                printf(" (PASSED)\n");
            } else {
                printf(" (FAILED)\n");
            }
            return;
        }
    }
    printf("\nStudent with roll number %d not found.\n", searchRoll);
}

// --- NEW FUNCTION: Calculate Average ---
void calculateAverage(struct Student db[], int count) {
    if (count == 0) {
        printf("\nNo students available to calculate an average.\n");
        return;
    }

    float totalMarks = 0;
    // Loop through all students and add their marks to the total
    for (int i = 0; i < count; i++) {
        totalMarks += db[i].marks;
    }

    // Divide the total by the number of students
    float average = totalMarks / count;
    printf("\nThe average marks for all %d students is: %.2f\n", count, average);
}

// --- NEW FUNCTION: Sort Students ---
void sortStudents(struct Student db[], int count) {
    if (count < 2) {
        printf("\nYou need at least 2 students to perform a sort.\n");
        return;
    }

    int sortChoice;
    printf("\n1. Sort by Ascending (Lowest marks first)\n");
    printf("2. Sort by Descending (Highest marks first)\n");
    printf("Enter your choice (1 or 2): ");
    scanf("%d", &sortChoice);

    // Bubble Sort Algorithm
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {

            // This variable acts as a flag. 1 means "Yes, swap them", 0 means "No, leave them"
            int shouldSwap = 0;

            // Logic for Ascending
            if (sortChoice == 1 && db[j].marks > db[j + 1].marks) {
                shouldSwap = 1;
            }
            // Logic for Descending
            else if (sortChoice == 2 && db[j].marks < db[j + 1].marks) {
                shouldSwap = 1;
            }

            // If they are out of order, swap their positions!
            if (shouldSwap == 1) {
                struct Student temp = db[j];
                db[j] = db[j + 1];
                db[j + 1] = temp;
            }
        }
    }
    printf("Students have been successfully sorted! Use 'Display all students' to see the new order.\n");
}

// ==========================================
//               MAIN PROGRAM
// ==========================================

int main() {
    char userName[50];
    struct Student *studentDatabase = NULL;
    int studentCount = 0;
    int choice;

    printf("==========================================\n");
    printf("   Welcome to the Student Record System   \n");
    printf("==========================================\n");
    printf("Please enter your first name to begin: ");
    scanf("%49s", userName);
    printf("\nHello, %s! Let's manage some student records.\n", userName);

    while (1) {
        printf("\n================ MAIN MENU ================\n");
        printf("1. Add a new student\n");
        printf("2. Display all students\n");
        printf("3. Modify a student's marks\n");
        printf("4. Save records to file\n");
        printf("5. Load records from file\n");
        printf("6. Search for a student\n");
        printf("7. Calculate average marks\n");
        printf("8. Sort students by marks\n");
        printf("9. Exit\n");
        printf("Enter your choice (1-9): ");
        scanf("%d", &choice);

        if (choice == 1) {
            studentDatabase = realloc(studentDatabase, (studentCount + 1) * sizeof(struct Student));
            if (studentDatabase == NULL) {
                printf("Critical Error: Out of memory!\n");
                break;
            }
            studentCount = addStudent(studentDatabase, studentCount);
        } else if (choice == 2) {
            displayStudents(studentDatabase, studentCount);
        } else if (choice == 3) {
            modifyStudent(studentDatabase, studentCount);
        } else if (choice == 4) {
            if (studentCount == 0) {
                printf("No records to save yet!\n");
            } else {
                saveToFile(studentDatabase, studentCount);
            }
        } else if (choice == 5) {
            FILE *file = fopen("students.txt", "r");
            if (file == NULL) {
                printf("No saved records found. Have you saved any yet?\n");
            } else {
                char tempName[50];
                int tempRoll;
                float tempMarks;
                while (fscanf(file, "%49s %d %f", tempName, &tempRoll, &tempMarks) == 3) {
                    studentDatabase = realloc(studentDatabase, (studentCount + 1) * sizeof(struct Student));
                    strcpy(studentDatabase[studentCount].name, tempName);
                    studentDatabase[studentCount].rollNumber = tempRoll;
                    studentDatabase[studentCount].marks = tempMarks;
                    studentCount++;
                }
                fclose(file);
                printf("Records loaded successfully! Current student count: %d\n", studentCount);
            }
        } else if (choice == 6) {
            searchStudent(studentDatabase, studentCount);
        } else if (choice == 7) {
            // --- CALL AVERAGE FUNCTION ---
            calculateAverage(studentDatabase, studentCount);
        } else if (choice == 8) {
            // --- CALL SORTING FUNCTION ---
            sortStudents(studentDatabase, studentCount);
        } else if (choice == 9) {
            printf("Exiting the program. Goodbye, %s!\n", userName);
            free(studentDatabase);
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}