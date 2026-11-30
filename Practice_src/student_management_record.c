//Problem was easy until String buffer issue not enter :<;
//Intial code was written by me , buffer problem in string fixed using AI.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student
{
    int roll;
    char *name;
    char *department;
    float cgpa;
};

// Clear leftover input
void clearBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Dynamically allocate a string
char *createString()
{
    char temp[100];

    fgets(temp, sizeof(temp), stdin);
    temp[strcspn(temp, "\n")] = '\0';

    char *str = malloc((strlen(temp) + 1) * sizeof(char));

    if (str == NULL)
        return NULL;

    strcpy(str, temp);

    return str;
}

// Input student details
int inputStudent(struct Student *s)
{
    printf("Student name: ");
    s->name = createString();

    if (s->name == NULL)
        return 0;

    printf("Department: ");
    s->department = createString();

    if (s->department == NULL)
    {
        free(s->name);
        s->name = NULL;
        return 0;
    }

    printf("Roll no.: ");
    if (scanf("%d", &s->roll) != 1)
    {
        clearBuffer();
        free(s->name);
        free(s->department);
        s->name = NULL;
        s->department = NULL;
        return 0;
    }

    printf("CGPA: ");
    if (scanf("%f", &s->cgpa) != 1)
    {
        clearBuffer();
        free(s->name);
        free(s->department);
        s->name = NULL;
        s->department = NULL;
        return 0;
    }

    clearBuffer();

    return 1;
}

// Display all students
void displayStudents(struct Student *s, int n)
{
    printf("\n%-8s %-20s %-20s %-10s %-10s\n",
           "S.No.", "Name", "Department", "Roll", "CGPA");

    for (int i = 0; i < n; i++)
    {
        printf("%-8d %-20s %-20s %-10d %-10.2f\n",
               i + 1,
               s[i].name,
               s[i].department,
               s[i].roll,
               s[i].cgpa);
    }
}

// Search student using roll number
int searchStudent(struct Student *s, int n, int roll)
{
    for (int i = 0; i < n; i++)
    {
        if (s[i].roll == roll)
        {
            printf("\nStudent Record Found!\n");
            printf("Name       : %s\n", s[i].name);
            printf("Department : %s\n", s[i].department);
            printf("Roll No.   : %d\n", s[i].roll);
            printf("CGPA       : %.2f\n", s[i].cgpa);

            return i;
        }
    }

    printf("Student Record Not Found!\n");
    return -1;
}

// Update student details
void updateStudent(struct Student *s, int n, int roll)
{
    int index = searchStudent(s, n, roll);

    if (index == -1)
        return;

    printf("\nEnter new details:\n");

    struct Student temp = {0};

    if (!inputStudent(&temp))
    {
        printf("Input failed. Original record preserved.\n");
        return;
    }

    // Prevent duplicate roll numbers
    for (int i = 0; i < n; i++)
    {
        if (i != index && s[i].roll == temp.roll)
        {
            printf("Roll number already exists!\n");
            free(temp.name);
            free(temp.department);
            return;
        }
    }

    free(s[index].name);
    free(s[index].department);

    s[index] = temp;

    printf("Record updated successfully!\n");
}

// Add more students using realloc
void addStudents(struct Student **s, int *n)
{
    int extra;

    printf("How many students to add? ");
    if (scanf("%d", &extra) != 1)
    {
        clearBuffer();
        printf("Invalid input!\n");
        return;
    }

    clearBuffer();

    if (extra <= 0)
    {
        printf("Invalid number!\n");
        return;
    }

    struct Student *temp = realloc(
        *s, (*n + extra) * sizeof(struct Student)
    );

    if (temp == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    *s = temp;

    int oldCount = *n;

    for (int i = oldCount; i < oldCount + extra; i++)
    {
        (*s)[i].name = NULL;
        (*s)[i].department = NULL;

        printf("\n--- Student %d ---\n", i + 1);

        if (!inputStudent(&(*s)[i]))
        {
            printf("Student input failed!\n");

            // Free partially or completely created records
            for (int j = oldCount; j <= i; j++)
            {
                free((*s)[j].name);
                free((*s)[j].department);
                (*s)[j].name = NULL;
                (*s)[j].department = NULL;
            }

            return;
        }

        // Check duplicate roll number
        int duplicate = 0;

        for (int j = 0; j < i; j++)
        {
            if ((*s)[j].roll == (*s)[i].roll)
            {
                duplicate = 1;
                break;
            }
        }

        if (duplicate)
        {
            printf("Duplicate roll number! Addition cancelled.\n");

            for (int j = oldCount; j <= i; j++)
            {
                free((*s)[j].name);
                free((*s)[j].department);
                (*s)[j].name = NULL;
                (*s)[j].department = NULL;
            }

            return;
        }
    }

    *n += extra;

    printf("\nStudents added successfully!\n");
}

// Free all dynamically allocated memory
void freeStudents(struct Student **s, int *n)
{
    if (*s == NULL)
        return;

    for (int i = 0; i < *n; i++)
    {
        free((*s)[i].name);
        free((*s)[i].department);
    }

    free(*s);

    *s = NULL;
    *n = 0;
}

// Main function
int main()
{
    int choice, n = 0, roll;

    struct Student *student = NULL;

    while (1)
    {
        printf("\n========== STUDENT MANAGEMENT SYSTEM ==========\n");

        printf("1. Create Student Records\n");
        printf("2. Display Student Records\n");
        printf("3. Search Student Record\n");
        printf("4. Update Student Record\n");
        printf("5. Add More Students\n");
        printf("6. Reset Student Records\n");
        printf("7. Exit\n");

        printf("\nEnter choice: ");

        if (scanf("%d", &choice) != 1)
        {
            clearBuffer();
            printf("Invalid input!\n");
            continue;
        }

        clearBuffer();

        switch (choice)
        {
            case 1:
            {
                if (student != NULL)
                {
                    printf("Records already exist. Reset first.\n");
                    break;
                }

                printf("Enter number of students: ");

                if (scanf("%d", &n) != 1)
                {
                    clearBuffer();
                    printf("Invalid input!\n");
                    n = 0;
                    break;
                }

                clearBuffer();

                if (n <= 0)
                {
                    printf("Invalid number!\n");
                    n = 0;
                    break;
                }

                student = calloc(n, sizeof(struct Student));

                if (student == NULL)
                {
                    printf("Memory allocation failed!\n");
                    n = 0;
                    break;
                }

                int success = 1;

                for (int i = 0; i < n; i++)
                {
                    printf("\n--- Student %d ---\n", i + 1);

                    if (!inputStudent(&student[i]))
                    {
                        printf("Input failed!\n");
                        success = 0;
                        break;
                    }
                }

                if (!success)
                    freeStudents(&student, &n);

                break;
            }

            case 2:
            {
                if (student == NULL)
                    printf("No student records found!\n");
                else
                    displayStudents(student, n);

                break;
            }

            case 3:
            {
                if (student == NULL)
                {
                    printf("No records found!\n");
                    break;
                }

                printf("Enter roll number: ");
                if (scanf("%d", &roll) != 1)
                {
                    clearBuffer();
                    printf("Invalid input!\n");
                    break;
                }

                clearBuffer();
                searchStudent(student, n, roll);

                break;
            }

            case 4:
            {
                if (student == NULL)
                {
                    printf("No records found!\n");
                    break;
                }

                printf("Enter roll number: ");
                if (scanf("%d", &roll) != 1)
                {
                    clearBuffer();
                    printf("Invalid input!\n");
                    break;
                }

                clearBuffer();
                updateStudent(student, n, roll);

                break;
            }

            case 5:
            {
                if (student == NULL)
                {
                    printf("Create records first!\n");
                    break;
                }

                addStudents(&student, &n);

                break;
            }

            case 6:
            {
                if (student == NULL)
                {
                    printf("No records to reset!\n");
                    break;
                }

                char verify;

                printf("Are you sure? (y/n): ");
                scanf(" %c", &verify);
                clearBuffer();

                if (verify == 'y' || verify == 'Y')
                {
                    freeStudents(&student, &n);
                    printf("Records reset successfully!\n");
                }
                else
                {
                    printf("Records preserved.\n");
                }

                break;
            }

            case 7:
            {
                freeStudents(&student, &n);

                printf("Program terminated successfully!\n");
                return 0;
            }

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
