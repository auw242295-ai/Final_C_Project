#include <stdio.h>

#define MAX 100

int main()
{
    int n, subjects;

    int roll[MAX];
    int marks[MAX * MAX];
    int total[MAX];

    float average[MAX];
    float percentage[MAX];
    char grade[MAX];

    int i, j;
    int choice;
    int searchRoll;
    int found;
    int studentIndex;
    int newMarks;

    int tempInt;
    float tempFloat;
    char tempChar;

    int highest, lowest;
    float subjectAverage;
    int subjectTotal;

    /* Input number of students and subjects */
    printf("Enter Number of Students: ");
    scanf("%d", &n);

    printf("Enter Number of Subjects: ");
    scanf("%d", &subjects);

    /* Validate number of students and subjects */
    if (n <= 0 || n > MAX || subjects <= 0 || subjects > MAX)
    {
        printf("\nInvalid number of students or subjects.\n");
        return 0;
    }

    /* Input student information */
    for (i = 0; i < n; i++)
    {
        printf("\nStudent %d\n", i + 1);

        printf("Roll Number: ");
        scanf("%d", &roll[i]);

        for (j = 0; j < subjects; j++)
        {
            do
            {
                printf("Enter Marks for Subject %d (0-100): ", j + 1);
                scanf("%d", &marks[i * subjects + j]);

                if (marks[i * subjects + j] < 0 ||
                    marks[i * subjects + j] > 100)
                {
                    printf("Invalid marks! Enter marks between 0 and 100.\n");
                }

            } while (marks[i * subjects + j] < 0 ||
                     marks[i * subjects + j] > 100);
        }
    }

    /* Update marks */
    printf("\nDo you want to update a student's marks?\n");
    printf("Enter 1 for Yes, 0 for No: ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        printf("\nEnter Roll Number to update: ");
        scanf("%d", &searchRoll);

        found = 0;

        for (i = 0; i < n; i++)
        {
            if (roll[i] == searchRoll)
            {
                found = 1;
                studentIndex = i;
                break;
            }
        }

        if (found == 1)
        {
            printf("\nStudent Found.\n");

            printf("Enter Subject Number to update (1-%d): ", subjects);
            scanf("%d", &j);

            if (j >= 1 && j <= subjects)
            {
                do
                {
                    printf("Enter New Marks (0-100): ");
                    scanf("%d", &newMarks);

                    if (newMarks < 0 || newMarks > 100)
                    {
                        printf("Invalid marks! Enter marks between 0 and 100.\n");
                    }

                } while (newMarks < 0 || newMarks > 100);

                marks[studentIndex * subjects + (j - 1)] = newMarks;

                printf("Marks Updated Successfully.\n");
            }
            else
            {
                printf("Invalid Subject Number.\n");
            }
        }
        else
        {
            printf("Student with Roll Number %d not found.\n", searchRoll);
        }
    }

    /* Calculate total, average, percentage and grade */
    for (i = 0; i < n; i++)
    {
        total[i] = 0;

        for (j = 0; j < subjects; j++)
        {
            total[i] = total[i] + marks[i * subjects + j];
        }

        average[i] = (float)total[i] / subjects;

        percentage[i] = (float)total[i] / (subjects * 100) * 100;

        if (percentage[i] >= 80)
        {
            grade[i] = 'A';
        }
        else if (percentage[i] >= 70)
        {
            grade[i] = 'B';
        }
        else if (percentage[i] >= 60)
        {
            grade[i] = 'C';
        }
        else if (percentage[i] >= 50)
        {
            grade[i] = 'D';
        }
        else
        {
            grade[i] = 'F';
        }
    }

    /* Subject-wise statistics */
    printf("\n========================================\n");
    printf("       SUBJECT PERFORMANCE\n");
    printf("========================================\n");

    for (j = 0; j < subjects; j++)
    {
        highest = marks[j];
        lowest = marks[j];
        subjectTotal = 0;

        for (i = 0; i < n; i++)
        {
            subjectTotal = subjectTotal + marks[i * subjects + j];

            if (marks[i * subjects + j] > highest)
            {
                highest = marks[i * subjects + j];
            }

            if (marks[i * subjects + j] < lowest)
            {
                lowest = marks[i * subjects + j];
            }
        }

        subjectAverage = (float)subjectTotal / n;

        printf("\nSubject %d\n", j + 1);
        printf("Highest Mark : %d\n", highest);
        printf("Lowest Mark  : %d\n", lowest);
        printf("Average Mark : %.2f\n", subjectAverage);
    }

    /* Linear Search */
    printf("\n========================================\n");
    printf("          STUDENT SEARCH\n");
    printf("========================================\n");

    printf("Enter Roll Number to Search: ");
    scanf("%d", &searchRoll);

    found = 0;

    for (i = 0; i < n; i++)
    {
        if (roll[i] == searchRoll)
        {
            found = 1;

            printf("\nRoll Number %d Found\n", roll[i]);
            printf("Marks: ");

            for (j = 0; j < subjects; j++)
            {
                printf("%d ", marks[i * subjects + j]);
            }

            printf("\nTotal: %d\n", total[i]);
            printf("Average: %.2f\n", average[i]);
            printf("Percentage: %.2f%%\n", percentage[i]);
            printf("Grade: %c\n", grade[i]);

            break;
        }
    }

    if (found == 0)
    {
        printf("\nRoll Number %d Not Found.\n", searchRoll);
    }

    /* Bubble Sort according to total marks */
    for (i = 0; i < n - 1; i++)
    {
        for (j = 0; j < n - i - 1; j++)
        {
            if (total[j] < total[j + 1])
            {
                /* Swap roll numbers */
                tempInt = roll[j];
                roll[j] = roll[j + 1];
                roll[j + 1] = tempInt;

                /* Swap totals */
                tempInt = total[j];
                total[j] = total[j + 1];
                total[j + 1] = tempInt;

                /* Swap averages */
                tempFloat = average[j];
                average[j] = average[j + 1];
                average[j + 1] = tempFloat;

                /* Swap percentages */
                tempFloat = percentage[j];
                percentage[j] = percentage[j + 1];
                percentage[j + 1] = tempFloat;

                /* Swap grades */
                tempChar = grade[j];
                grade[j] = grade[j + 1];
                grade[j + 1] = tempChar;

                /* Swap all subject marks */
                for (int k = 0; k < subjects; k++)
                {
                    tempInt = marks[j * subjects + k];

                    marks[j * subjects + k] =
                        marks[(j + 1) * subjects + k];

                    marks[(j + 1) * subjects + k] = tempInt;
                }
            }
        }
    }

    /* Display final results and ranking */
    printf("\n========================================\n");
    printf("       CLASS RANKING & RESULTS\n");
    printf("========================================\n");

    for (i = 0; i < n; i++)
    {
        printf("\nRank %d\n", i + 1);
        printf("Roll Number : %d\n", roll[i]);

        printf("Marks       : ");

        for (j = 0; j < subjects; j++)
        {
            printf("%d ", marks[i * subjects + j]);
        }

        printf("\nTotal       : %d\n", total[i]);
        printf("Average     : %.2f\n", average[i]);
        printf("Percentage  : %.2f%%\n", percentage[i]);
        printf("Grade       : %c\n", grade[i]);
    }

    printf("\n========================================\n");
    printf("        PROJECT COMPLETED\n");
    printf("========================================\n");

    return 0;
}
