
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "student.h"
#include "file.h"

static int readInt(const char *message)
{
    char line[100];
    char *end;
    long value;

    while (1) {
        printf("%s", message);

        if (fgets(line, sizeof(line), stdin) == NULL)
            exit(0);

        value = strtol(line, &end, 10);

        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r')
            end++;

        if (end != line && *end == '\0')
            return (int)value;

        printf("Invalid input. Try again.\n");
    }
}

static float readMarks(const char *message)
{
    char line[100];
    char *end;
    float value;

    while (1) {
        printf("%s", message);

        if (fgets(line, sizeof(line), stdin) == NULL)
            exit(0);

        value = strtof(line, &end);

        while (*end == ' ' || *end == '\t' ||
               *end == '\n' || *end == '\r')
            end++;

        if (end != line && *end == '\0' &&
            value >= 0 && value <= 100)
            return value;

        printf("Enter marks between 0 and 100.\n");
    }
}

static void readName(char name[], int size)
{
    printf("Enter student name: ");

    if (fgets(name, size, stdin) == NULL)
        exit(0);

    name[strcspn(name, "\n")] = '\0';

    if (name[0] == '\0') {
        strcpy(name, "Unknown");
    }
}

void calculateResults(Student *s)
{
    s->total = 0;

    for (int i = 0; i < SUBJECTS; i++)
        s->total += s->marks[i];

    s->percentage = s->total / SUBJECTS;

    if (s->percentage >= 90)
        strcpy(s->grade, "A+");
    else if (s->percentage >= 80)
        strcpy(s->grade, "A");
    else if (s->percentage >= 70)
        strcpy(s->grade, "B");
    else if (s->percentage >= 60)
        strcpy(s->grade, "C");
    else if (s->percentage >= 50)
        strcpy(s->grade, "D");
    else
        strcpy(s->grade, "F");
}

void addStudent(void)
{
    Student students[MAX_STUDENTS];
    int count = loadStudents(students, MAX_STUDENTS);

    if (count >= MAX_STUDENTS) {
        printf("Student storage is full!\n");
        return;
    }

    Student s;

    s.rollNo = readInt("Enter roll number: ");

    for (int i = 0; i < count; i++) {
        if (students[i].rollNo == s.rollNo) {
            printf("Roll number already exists!\n");
            return;
        }
    }

    readName(s.name, sizeof(s.name));

    printf("\nEnter marks for 5 subjects:\n");

    for (int i = 0; i < SUBJECTS; i++) {
        char prompt[50];
        snprintf(prompt, sizeof(prompt),
                 "Subject %d marks: ", i + 1);

        s.marks[i] = readMarks(prompt);
    }

    calculateResults(&s);

    students[count] = s;
    count++;

    if (saveStudents(students, count))
        printf("\nStudent added successfully!\n");
    else
        printf("\nError saving student record!\n");
}

void displayStudents(void)
{
    Student students[MAX_STUDENTS];
    int count = loadStudents(students, MAX_STUDENTS);

    if (count == 0) {
        printf("\nNo student records found.\n");
        return;
    }

    printf("\n========== STUDENT RECORDS ==========\n");

    for (int i = 0; i < count; i++) {
        printf("\nRoll Number : %d", students[i].rollNo);
        printf("\nName        : %s", students[i].name);
        printf("\nTotal Marks : %.2f", students[i].total);
        printf("\nPercentage  : %.2f%%",
               students[i].percentage);
        printf("\nGrade       : %s\n", students[i].grade);
    }
}

void searchStudent(void)
{
    Student students[MAX_STUDENTS];
    int count = loadStudents(students, MAX_STUDENTS);
    int roll = readInt("Enter roll number to search: ");

    for (int i = 0; i < count; i++) {
        if (students[i].rollNo == roll) {
            printf("\nStudent Found!\n");
            printf("Name       : %s\n", students[i].name);
            printf("Total      : %.2f\n", students[i].total);
            printf("Percentage : %.2f%%\n",
                   students[i].percentage);
            printf("Grade      : %s\n", students[i].grade);
            return;
        }
    }

    printf("\nStudent not found!\n");
}

void updateStudent(void)
{
    Student students[MAX_STUDENTS];
    int count = loadStudents(students, MAX_STUDENTS);
    int roll = readInt("Enter roll number to update: ");

    for (int i = 0; i < count; i++) {
        if (students[i].rollNo == roll) {
            readName(students[i].name,
                     sizeof(students[i].name));

            printf("\nEnter updated marks:\n");

            for (int j = 0; j < SUBJECTS; j++) {
                char prompt[50];
                snprintf(prompt, sizeof(prompt),
                         "Subject %d marks: ", j + 1);

                students[i].marks[j] = readMarks(prompt);
            }

            calculateResults(&students[i]);

            if (saveStudents(students, count))
                printf("\nRecord updated successfully!\n");
            else
                printf("\nError updating record!\n");

            return;
        }
    }

    printf("\nStudent not found!\n");
}

void deleteStudent(void)
{
    Student students[MAX_STUDENTS];
    int count = loadStudents(students, MAX_STUDENTS);
    int roll = readInt("Enter roll number to delete: ");

    for (int i = 0; i < count; i++) {
        if (students[i].rollNo == roll) {

            for (int j = i; j < count - 1; j++)
                students[j] = students[j + 1];

            count--;

            if (saveStudents(students, count))
                printf("\nStudent deleted successfully!\n");
            else
                printf("\nError deleting record!\n");

            return;
        }
    }

    printf("\nStudent not found!\n");
}
