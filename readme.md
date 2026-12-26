# Student Record System with File Persistence

Roll number: 26011CSEAI0224

## What the project does

A menu-driven C program that manages student records.

- Add, display, search (by roll number) and update students
- Computes GPA from marks in 5 subjects
- Saves records to `students.txt` and loads them when the program starts
- Checks dates, marks, duplicate roll numbers and file errors

C concepts used: `struct` with a nested `struct Date`, an array of structures,
`struct Student *` pointers with `->`, and file I/O (`fopen`, `fprintf`,
`fscanf`, `fclose`).

GPA (10-point scale): each subject gets a grade point and the GPA is their average.

| Marks | 90-100 | 80-89 | 70-79 | 60-69 | 50-59 | 40-49 | below 40 |
|-------|--------|-------|-------|-------|-------|-------|----------|
| Point | 10     | 9     | 8     | 7     | 6     | 5     | 0        |

Limits: up to 100 students; roll number is one word of up to 19 characters.

## How to compile and run

You need GCC.

```
gcc -Wall -Wextra -std=c11 student_record.c -o student_record
./student_record
```

On Windows, run `student_record.exe` instead of `./student_record`.

Records are saved automatically after adding or updating. The data file is
created in the folder you run the program from.

## Sample input and output

The menu is shown once here; it repeats after every operation.

```
Loaded 0 record(s).

===== Student Record System =====
1. Add student
2. Display all
3. Search
4. Update
5. Save to file
6. Load from file
0. Exit
Choice: 1
Roll number: 101
Name: Asha Rao
Date of birth (DD MM YYYY): 29 02 2007
Invalid date.
Date of birth (DD MM YYYY): 29 02 2008
Marks in subject 1: 95
Marks in subject 2: 82
Marks in subject 3: 76
Marks in subject 4: 68
Marks in subject 5: 91
Student added. GPA = 8.80

Choice: 3
Roll number to search: 101

Roll : 101
Name : Asha Rao
DOB  : 29-02-2008
Marks: 95 82 76 68 91
GPA  : 8.80

Choice: 0
Goodbye!
```
