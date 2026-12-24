
#ifndef STUDENT_H
#define STUDENT_H

#define MAX_STUDENTS 100
#define SUBJECTS 5

typedef struct {
    int rollNo;
    char name[50];
    float marks[SUBJECTS];
    float total;
    float percentage;
    char grade[3];
} Student;

void addStudent(void);
void displayStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);

void calculateResults(Student *s);

#endif
