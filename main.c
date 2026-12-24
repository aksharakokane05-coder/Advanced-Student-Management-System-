
#include <stdio.h>
#include <stdlib.h>
#include "student.h"

int main(void)
{
    int choice;

    printf("\n");
    printf("====================================\n");
    printf("   ADVANCED STUDENT MANAGEMENT SYSTEM\n");
    printf("====================================\n");

    do {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");

        char input[100];
        char *end;

        if (fgets(input, sizeof(input), stdin) == NULL)
            break;

        long value = strtol(input, &end, 10);

        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r')
            end++;

        if (end == input || *end != '\0') {
            printf("Invalid choice! Try again.\n");
            continue;
        }

        choice = (int)value;

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                printf("\nThank you for using the system!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 6);

    return 0;
}
