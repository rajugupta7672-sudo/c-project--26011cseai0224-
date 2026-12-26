#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Date {
    int day, month, year;
};

struct Student {
    char roll[20];
    char name[50];
    struct Date dob;
    int marks[5];
    float gpa;
};

void clearLine()
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

int readInt(int min, int max)
{
    int value, result;

    while (1) {
        result = scanf("%d", &value);
        if (result == EOF)
            exit(0);
        clearLine();
        if (result == 1 && value >= min && value <= max)
            return value;
        printf("Enter a number from %d to %d: ", min, max);
    }
}

void readRoll(char *roll)
{
    if (scanf("%19s", roll) != 1)
        exit(0);
    clearLine();
}

int isValidDate(struct Date *d)
{
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (d->year < 1900 || d->year > 2100 || d->month < 1 || d->month > 12)
        return 0;
    if ((d->year % 4 == 0 && d->year % 100 != 0) || d->year % 400 == 0)
        days[1] = 29;
    return d->day >= 1 && d->day <= days[d->month - 1];
}

void computeGPA(struct Student *s)
{
    int i, total = 0;

    for (i = 0; i < 5; i++) {
        int m = s->marks[i];
        if (m >= 90)      total += 10;
        else if (m >= 80) total += 9;
        else if (m >= 70) total += 8;
        else if (m >= 60) total += 7;
        else if (m >= 50) total += 6;
        else if (m >= 40) total += 5;
    }
    s->gpa = (float)total / 5;
}

struct Student *findStudent(struct Student *list, int count, char *roll)
{
    struct Student *s;

    for (s = list; s < list + count; s++)
        if (strcmp(s->roll, roll) == 0)
            return s;
    return NULL;
}

void inputDetails(struct Student *s)
{
    int i, result;

    printf("Name: ");
    if (scanf(" %49[^\n]", s->name) != 1)
        exit(0);
    clearLine();

    while (1) {
        printf("Date of birth (DD MM YYYY): ");
        result = scanf("%d %d %d", &s->dob.day, &s->dob.month, &s->dob.year);
        if (result == EOF)
            exit(0);
        clearLine();
        if (result == 3 && isValidDate(&s->dob))
            break;
        printf("Invalid date.\n");
    }

    for (i = 0; i < 5; i++) {
        printf("Marks in subject %d: ", i + 1);
        s->marks[i] = readInt(0, 100);
    }
    computeGPA(s);
}

int addStudent(struct Student *list, int *count)
{
    struct Student *s;
    char roll[20];

    if (*count >= 100) {
        printf("Record list is full.\n");
        return 0;
    }
    printf("Roll number: ");
    readRoll(roll);
    if (findStudent(list, *count, roll) != NULL) {
        printf("That roll number already exists.\n");
        return 0;
    }
    s = list + *count;
    strcpy(s->roll, roll);
    inputDetails(s);
    (*count)++;
    printf("Student added. GPA = %.2f\n", s->gpa);
    return 1;
}

void displayStudent(struct Student *s)
{
    int i;

    printf("\nRoll : %s\nName : %s\n", s->roll, s->name);
    printf("DOB  : %02d-%02d-%04d\nMarks:", s->dob.day, s->dob.month, s->dob.year);
    for (i = 0; i < 5; i++)
        printf(" %d", s->marks[i]);
    printf("\nGPA  : %.2f\n", s->gpa);
}

int updateStudent(struct Student *list, int count)
{
    struct Student *s;
    char roll[20];

    printf("Roll number to update: ");
    readRoll(roll);
    s = findStudent(list, count, roll);
    if (s == NULL) {
        printf("Student not found.\n");
        return 0;
    }
    displayStudent(s);
    printf("Enter new details:\n");
    inputDetails(s);
    printf("Record updated. GPA = %.2f\n", s->gpa);
    return 1;
}

int saveRecords(struct Student *list, int count)
{
    struct Student *s;
    int i;
    FILE *fp = fopen("students.txt", "w");

    if (fp == NULL) {
        printf("Cannot save records.\n");
        return 0;
    }
    fprintf(fp, "%d\n", count);
    for (s = list; s < list + count; s++) {
        fprintf(fp, "%s\n%s\n", s->roll, s->name);
        fprintf(fp, "%d %d %d\n", s->dob.day, s->dob.month, s->dob.year);
        for (i = 0; i < 5; i++)
            fprintf(fp, "%d ", s->marks[i]);
        fprintf(fp, "\n");
    }
    fclose(fp);
    return 1;
}

int loadRecords(struct Student *list, int *count)
{
    struct Student temp[100];
    struct Student *s;
    int i, n, ok;
    FILE *fp = fopen("students.txt", "r");

    if (fp == NULL)
        return 0;

    ok = fscanf(fp, "%d", &n) == 1 && n >= 0 && n <= 100;
    for (s = temp; ok && s < temp + n; s++) {
        ok = fscanf(fp, "%19s %49[^\n] %d %d %d", s->roll, s->name,
                    &s->dob.day, &s->dob.month, &s->dob.year) == 5
             && isValidDate(&s->dob);
        for (i = 0; ok && i < 5; i++)
            ok = fscanf(fp, "%d", &s->marks[i]) == 1
                 && s->marks[i] >= 0 && s->marks[i] <= 100;
        if (ok)
            computeGPA(s);
    }
    fclose(fp);

    if (!ok)
        return -1;
    for (i = 0; i < n; i++)
        list[i] = temp[i];
    *count = n;
    return 1;
}

int main(void)
{
    struct Student students[100];
    struct Student *s;
    char roll[20];
    int count = 0, choice, result;

    result = loadRecords(students, &count);
    if (result == -1) {
        printf("%s is damaged. Fix or remove it, then run again.\n", "students.txt");
        return 1;
    }
    printf("Loaded %d record(s).\n", count);

    do {
        printf("\n===== Student Record System =====\n"
               "1. Add student\n2. Display all\n3. Search\n"
               "4. Update\n5. Save to file\n6. Load from file\n0. Exit\n");
        printf("Choice: ");
        choice = readInt(0, 6);

        switch (choice) {
        case 1:
            if (addStudent(students, &count))
                saveRecords(students, count);
            break;
        case 2:
            if (count == 0)
                printf("No records.\n");
            for (s = students; s < students + count; s++)
                displayStudent(s);
            break;
        case 3:
            printf("Roll number to search: ");
            readRoll(roll);
            s = findStudent(students, count, roll);
            if (s != NULL)
                displayStudent(s);
            else
                printf("Student not found.\n");
            break;
        case 4:
            if (updateStudent(students, count))
                saveRecords(students, count);
            break;
        case 5:
            if (saveRecords(students, count))
                printf("Saved %d record(s).\n", count);
            break;
        case 6:
            result = loadRecords(students, &count);
            if (result == 1)
                printf("Loaded %d record(s).\n", count);
            else
                printf(result == 0 ? "No saved file found.\n"
                                   : "File is damaged. Nothing loaded.\n");
            break;
        }
    } while (choice != 0);

    printf("Goodbye!\n");
    return 0;
}
