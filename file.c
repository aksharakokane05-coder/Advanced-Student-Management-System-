
#include <stdio.h>
#include "file.h"

#define FILE_NAME "students.dat"

int loadStudents(Student students[], int max)
{
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
        return 0;

    int count = (int)fread(
        students, sizeof(Student), max, fp
    );

    fclose(fp);
    return count;
}

int saveStudents(Student students[], int count)
{
    FILE *fp = fopen(FILE_NAME, "wb");

    if (fp == NULL)
        return 0;

    int written = (int)fwrite(
        students, sizeof(Student), count, fp
    );

    fclose(fp);

    return written == count;
}
