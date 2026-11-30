#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#ifdef _WIN32
#define strcasecmp _stricmp
#endif

#define MAX_STUDENTS 100
#define SUBJECTS 5
#define NAME_LENGTH 50
#define BRANCH_LENGTH 30
#define FILE_NAME "students.dat"

struct Student
{
    int roll;
    char name[NAME_LENGTH];
    char branch[BRANCH_LENGTH];
    int semester;

    float marks[SUBJECTS];

    float total;
    float percentage;
    char grade;
};

/* Input */
void clearInputBuffer(void);
void readString(char str[], int size);
int isValidName(const char name[]);
int isDuplicateRoll(struct Student students[], int count, int roll);
int getValidRoll(struct Student students[], int count);
int getValidMarks(int subjectNumber);
int getValidSemester(void);

/* Result */
void calculateResult(struct Student *student);
char calculateGrade(float percentage);

/* Student operations */
void addStudent(struct Student students[], int *count);
void displayStudent(struct Student student);
void displayAllStudents(struct Student students[], int count);
void searchByRoll(struct Student students[], int count);
void searchByName(struct Student students[], int count);
void updateStudent(struct Student students[], int count);
void deleteStudent(struct Student students[], int *count);

/* Sorting */
void sortByRoll(struct Student students[], int count);
void sortByName(struct Student students[], int count);
void sortByPercentage(struct Student students[], int count);

/* Statistics */
void displayTopper(struct Student students[], int count);
void displayLowest(struct Student students[], int count);
void displayStatistics(struct Student students[], int count);
void displayGradeDistribution(struct Student students[], int count);

/* File handling */
void saveToFile(struct Student students[], int count);
int loadFromFile(struct Student students[], int *count);

/* Menu */
void displayMenu(void);


/* ==================== MAIN ==================== */

int main()
{
    struct Student students[MAX_STUDENTS];

    int count = 0;
    int choice;

    loadFromFile(students, &count);

    printf("\n");
    printf("====================================================\n");
    printf("          STUDENT MANAGEMENT SYSTEM V5\n");
    printf("====================================================\n");

    if (count > 0)
    {
        printf("Loaded %d student(s) from file.\n", count);
    }
    else
    {
        printf("No previous student data found.\n");
    }

    while (1)
    {
        displayMenu();

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input! Enter a number.\n");
            clearInputBuffer();
            continue;
        }

        clearInputBuffer();

        switch (choice)
        {
            case 1:
                addStudent(students, &count);
                break;

            case 2:
                displayAllStudents(students, count);
                break;

            case 3:
                searchByRoll(students, count);
                break;

            case 4:
                searchByName(students, count);
                break;

            case 5:
                updateStudent(students, count);
                break;

            case 6:
                deleteStudent(students, &count);
                break;

            case 7:
                sortByRoll(students, count);
                break;

            case 8:
                sortByName(students, count);
                break;

            case 9:
                sortByPercentage(students, count);
                break;

            case 10:
                displayTopper(students, count);
                break;

            case 11:
                displayLowest(students, count);
                break;

            case 12:
                displayStatistics(students, count);
                break;

            case 13:
                displayGradeDistribution(students, count);
                break;

            case 14:
                saveToFile(students, count);
                printf("\nData saved successfully.\n");
                break;

            case 15:
                saveToFile(students, count);
                printf("\nData saved successfully.\n");
                printf("Thank you for using the system!\n");
                return 0;

            default:
                printf("\nInvalid choice! Select 1-15.\n");
        }
    }

    return 0;
}


/* ==================== MENU ==================== */

void displayMenu(void)
{
    printf("\n");
    printf("====================================================\n");
    printf("                     MAIN MENU\n");
    printf("====================================================\n");

    printf(" 1. Add Student\n");
    printf(" 2. Display All Students\n");
    printf(" 3. Search Student by Roll Number\n");
    printf(" 4. Search Student by Name\n");
    printf(" 5. Update Student\n");
    printf(" 6. Delete Student\n");

    printf("\n---------------- SORTING ---------------------------\n");

    printf(" 7. Sort by Roll Number\n");
    printf(" 8. Sort by Name\n");
    printf(" 9. Sort by Percentage\n");

    printf("\n---------------- STATISTICS ------------------------\n");

    printf("10. Display Topper\n");
    printf("11. Display Lowest Scorer\n");
    printf("12. Class Statistics\n");
    printf("13. Grade Distribution\n");

    printf("\n---------------- FILE ------------------------------\n");

    printf("14. Save Data\n");
    printf("15. Save & Exit\n");

    printf("====================================================\n");
}


/* ==================== INPUT ==================== */

void clearInputBuffer(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}


void readString(char str[], int size)
{
    fgets(str, size, stdin);

    str[strcspn(str, "\n")] = '\0';
}


int isValidName(const char name[])
{
    int i;

    if (strlen(name) == 0)
    {
        return 0;
    }

    for (i = 0; name[i] != '\0'; i++)
    {
        if (!isalpha((unsigned char)name[i]) &&
            name[i] != ' ')
        {
            return 0;
        }
    }

    return 1;
}


int isDuplicateRoll(struct Student students[], int count, int roll)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (students[i].roll == roll)
        {
            return 1;
        }
    }

    return 0;
}


int getValidRoll(struct Student students[], int count)
{
    int roll;

    while (1)
    {
        printf("Enter roll number: ");

        if (scanf("%d", &roll) != 1)
        {
            printf("Invalid input! Enter numbers only.\n");
            clearInputBuffer();
            continue;
        }

        clearInputBuffer();

        if (roll <= 0)
        {
            printf("Roll number must be positive.\n");
            continue;
        }

        if (isDuplicateRoll(students, count, roll))
        {
            printf("Roll number already exists!\n");
            continue;
        }

        return roll;
    }
}


int getValidSemester(void)
{
    int semester;

    while (1)
    {
        printf("Enter semester (1-8): ");

        if (scanf("%d", &semester) != 1)
        {
            printf("Invalid input!\n");
            clearInputBuffer();
            continue;
        }

        clearInputBuffer();

        if (semester < 1 || semester > 8)
        {
            printf("Semester must be between 1 and 8.\n");
            continue;
        }

        return semester;
    }
}


int getValidMarks(int subjectNumber)
{
    float marks;

    while (1)
    {
        printf("Enter marks for Subject %d (0-100): ",
               subjectNumber);

        if (scanf("%f", &marks) != 1)
        {
            printf("Invalid input! Enter numbers only.\n");
            clearInputBuffer();
            continue;
        }

        clearInputBuffer();

        if (marks < 0 || marks > 100)
        {
            printf("Marks must be between 0 and 100.\n");
            continue;
        }

        return marks;
    }
}


/* ==================== RESULT ==================== */

char calculateGrade(float percentage)
{
    if (percentage >= 90)
        return 'A';

    else if (percentage >= 80)
        return 'B';

    else if (percentage >= 70)
        return 'C';

    else if (percentage >= 60)
        return 'D';

    else if (percentage >= 40)
        return 'E';

    else
        return 'F';
}


void calculateResult(struct Student *student)
{
    int i;

    student->total = 0;

    for (i = 0; i < SUBJECTS; i++)
    {
        student->total += student->marks[i];
    }

    student->percentage =
        student->total / SUBJECTS;

    student->grade =
        calculateGrade(student->percentage);
}


/* ==================== ADD ==================== */

void addStudent(struct Student students[], int *count)
{
    struct Student newStudent;

    int i;

    if (*count >= MAX_STUDENTS)
    {
        printf("\nStudent limit reached!\n");
        return;
    }

    printf("\n");
    printf("====================================================\n");
    printf("                  ADD STUDENT\n");
    printf("====================================================\n");

    newStudent.roll =
        getValidRoll(students, *count);

    printf("Enter student name: ");
    readString(newStudent.name, NAME_LENGTH);

    while (!isValidName(newStudent.name))
    {
        printf("Invalid name! Use letters and spaces only.\n");
        printf("Enter student name: ");

        readString(newStudent.name, NAME_LENGTH);
    }

    printf("Enter branch: ");
    readString(newStudent.branch, BRANCH_LENGTH);

    newStudent.semester =
        getValidSemester();

    printf("\nEnter marks:\n");

    for (i = 0; i < SUBJECTS; i++)
    {
        newStudent.marks[i] =
            getValidMarks(i + 1);
    }

    calculateResult(&newStudent);

    students[*count] = newStudent;

    (*count)++;

    saveToFile(students, *count);

    printf("\nStudent added successfully!\n");
}


/* ==================== DISPLAY ONE ==================== */

void displayStudent(struct Student student)
{
    int i;

    printf("\n----------------------------------------------------\n");

    printf("Roll Number : %d\n", student.roll);
    printf("Name        : %s\n", student.name);
    printf("Branch      : %s\n", student.branch);
    printf("Semester    : %d\n", student.semester);

    printf("\nMarks:\n");

    for (i = 0; i < SUBJECTS; i++)
    {
        printf("Subject %d   : %.2f\n",
               i + 1,
               student.marks[i]);
    }

    printf("\nTotal       : %.2f / 500\n",
           student.total);

    printf("Percentage  : %.2f%%\n",
           student.percentage);

    printf("Grade       : %c\n",
           student.grade);

    printf("----------------------------------------------------\n");
}


/* ==================== DISPLAY ALL ==================== */

void displayAllStudents(struct Student students[], int count)
{
    int i;

    if (count == 0)
    {
        printf("\nNo students available.\n");
        return;
    }

    printf("\n");
    printf("==============================================================\n");
    printf("                     ALL STUDENTS\n");
    printf("==============================================================\n");

    printf("%-8s %-22s %-15s %-8s %-12s %-6s\n",
           "Roll",
           "Name",
           "Branch",
           "Sem",
           "Percentage",
           "Grade");

    printf("--------------------------------------------------------------\n");

    for (i = 0; i < count; i++)
    {
        printf("%-8d %-22s %-15s %-8d %-12.2f %-6c\n",
               students[i].roll,
               students[i].name,
               students[i].branch,
               students[i].semester,
               students[i].percentage,
               students[i].grade);
    }

    printf("==============================================================\n");
}


/* ==================== SEARCH ROLL ==================== */

void searchByRoll(struct Student students[], int count)
{
    int roll;
    int i;

    if (count == 0)
    {
        printf("\nNo students available.\n");
        return;
    }

    printf("\nEnter roll number: ");

    if (scanf("%d", &roll) != 1)
    {
        printf("Invalid input!\n");
        clearInputBuffer();
        return;
    }

    clearInputBuffer();

    for (i = 0; i < count; i++)
    {
        if (students[i].roll == roll)
        {
            printf("\nStudent found!\n");

            displayStudent(students[i]);

            return;
        }
    }

    printf("\nStudent not found.\n");
}


/* ==================== SEARCH NAME ==================== */

void searchByName(struct Student students[], int count)
{
    char searchName[NAME_LENGTH];

    int i;
    int found = 0;

    if (count == 0)
    {
        printf("\nNo students available.\n");
        return;
    }

    printf("\nEnter name to search: ");

    readString(searchName, NAME_LENGTH);

    for (i = 0; i < count; i++)
    {
        if (strcasecmp(students[i].name,
                       searchName) == 0)
        {
            displayStudent(students[i]);

            found = 1;
        }
    }

    if (!found)
    {
        printf("\nNo student found.\n");
    }
}


/* ==================== UPDATE ==================== */

void updateStudent(struct Student students[], int count)
{
    int roll;
    int index = -1;
    int i;

    if (count == 0)
    {
        printf("\nNo students available.\n");
        return;
    }

    printf("\nEnter roll number to update: ");

    if (scanf("%d", &roll) != 1)
    {
        printf("Invalid input!\n");
        clearInputBuffer();
        return;
    }

    clearInputBuffer();

    for (i = 0; i < count; i++)
    {
        if (students[i].roll == roll)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        printf("\nStudent not found.\n");
        return;
    }

    printf("\nCurrent information:\n");

    displayStudent(students[index]);

    printf("\nEnter new information:\n");

    printf("Enter new name: ");

    readString(students[index].name,
               NAME_LENGTH);

    while (!isValidName(students[index].name))
    {
        printf("Invalid name!\n");
        printf("Enter new name: ");

        readString(students[index].name,
                   NAME_LENGTH);
    }

    printf("Enter new branch: ");

    readString(students[index].branch,
               BRANCH_LENGTH);

    students[index].semester =
        getValidSemester();

    printf("\nEnter new marks:\n");

    for (i = 0; i < SUBJECTS; i++)
    {
        students[index].marks[i] =
            getValidMarks(i + 1);
    }

    calculateResult(&students[index]);

    saveToFile(students, count);

    printf("\nStudent updated successfully!\n");
}


/* ==================== DELETE ==================== */

void deleteStudent(struct Student students[], int *count)
{
    int roll;
    int index = -1;
    int i;

    char confirmation;

    if (*count == 0)
    {
        printf("\nNo students available.\n");
        return;
    }

    printf("\nEnter roll number to delete: ");

    if (scanf("%d", &roll) != 1)
    {
        printf("Invalid input!\n");
        clearInputBuffer();
        return;
    }

    clearInputBuffer();

    for (i = 0; i < *count; i++)
    {
        if (students[i].roll == roll)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        printf("\nStudent not found.\n");
        return;
    }

    printf("\nStudent selected:\n");

    displayStudent(students[index]);

    printf("Are you sure? (Y/N): ");

    scanf(" %c", &confirmation);

    clearInputBuffer();

    if (confirmation != 'Y' &&
        confirmation != 'y')
    {
        printf("\nDeletion cancelled.\n");
        return;
    }

    for (i = index; i < *count - 1; i++)
    {
        students[i] = students[i + 1];
    }

    (*count)--;

    saveToFile(students, *count);

    printf("\nStudent deleted successfully!\n");
}


/* ==================== SORT ROLL ==================== */

void sortByRoll(struct Student students[], int count)
{
    int i;
    int j;

    struct Student temp;

    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            if (students[j].roll >
                students[j + 1].roll)
            {
                temp = students[j];

                students[j] =
                    students[j + 1];

                students[j + 1] =
                    temp;
            }
        }
    }

    printf("\nSorted by roll number.\n");
}


/* ==================== SORT NAME ==================== */

void sortByName(struct Student students[], int count)
{
    int i;
    int j;

    struct Student temp;

    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            if (strcasecmp(students[j].name,
                           students[j + 1].name) > 0)
            {
                temp = students[j];

                students[j] =
                    students[j + 1];

                students[j + 1] =
                    temp;
            }
        }
    }

    printf("\nSorted alphabetically.\n");
}


/* ==================== SORT PERCENTAGE ==================== */

void sortByPercentage(struct Student students[], int count)
{
    int i;
    int j;

    struct Student temp;

    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            if (students[j].percentage <
                students[j + 1].percentage)
            {
                temp = students[j];

                students[j] =
                    students[j + 1];

                students[j + 1] =
                    temp;
            }
        }
    }

    printf("\nSorted by percentage (highest first).\n");
}


/* ==================== TOPPER ==================== */

void displayTopper(struct Student students[], int count)
{
    int i;
    int topper = 0;

    if (count == 0)
    {
        printf("\nNo students available.\n");
        return;
    }

    for (i = 1; i < count; i++)
    {
        if (students[i].percentage >
            students[topper].percentage)
        {
            topper = i;
        }
    }

    printf("\n================ TOPPER ================\n");

    displayStudent(students[topper]);
}


/* ==================== LOWEST ==================== */

void displayLowest(struct Student students[], int count)
{
    int i;
    int lowest = 0;

    if (count == 0)
    {
        printf("\nNo students available.\n");
        return;
    }

    for (i = 1; i < count; i++)
    {
        if (students[i].percentage <
            students[lowest].percentage)
        {
            lowest = i;
        }
    }

    printf("\n============= LOWEST SCORER =============\n");

    displayStudent(students[lowest]);
}


/* ==================== STATISTICS ==================== */

void displayStatistics(struct Student students[], int count)
{
    int i;

    int passed = 0;
    int failed = 0;

    float totalPercentage = 0;
    float averagePercentage;

    if (count == 0)
    {
        printf("\nNo students available.\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        totalPercentage += students[i].percentage;

        if (students[i].percentage >= 40)
            passed++;
        else
            failed++;
    }

    averagePercentage =
        totalPercentage / count;

    printf("\n");
    printf("====================================================\n");
    printf("                 CLASS STATISTICS\n");
    printf("====================================================\n");

    printf("Total Students     : %d\n", count);

    printf("Average Percentage : %.2f%%\n",
           averagePercentage);

    printf("Passed Students    : %d\n", passed);

    printf("Failed Students    : %d\n", failed);

    printf("Pass Percentage    : %.2f%%\n",
           (passed * 100.0) / count);

    printf("Fail Percentage    : %.2f%%\n",
           (failed * 100.0) / count);

    printf("====================================================\n");
}


/* ==================== GRADE DISTRIBUTION ==================== */

void displayGradeDistribution(struct Student students[], int count)
{
    int i;

    int A = 0;
    int B = 0;
    int C = 0;
    int D = 0;
    int E = 0;
    int F = 0;

    if (count == 0)
    {
        printf("\nNo students available.\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        switch (students[i].grade)
        {
            case 'A':
                A++;
                break;

            case 'B':
                B++;
                break;

            case 'C':
                C++;
                break;

            case 'D':
                D++;
                break;

            case 'E':
                E++;
                break;

            case 'F':
                F++;
                break;
        }
    }

    printf("\n");
    printf("====================================================\n");
    printf("                GRADE DISTRIBUTION\n");
    printf("====================================================\n");

    printf("Grade A : %d student(s)\n", A);
    printf("Grade B : %d student(s)\n", B);
    printf("Grade C : %d student(s)\n", C);
    printf("Grade D : %d student(s)\n", D);
    printf("Grade E : %d student(s)\n", E);
    printf("Grade F : %d student(s)\n", F);

    printf("====================================================\n");
}


/* ==================== SAVE ==================== */

void saveToFile(struct Student students[], int count)
{
    FILE *file;

    file = fopen(FILE_NAME, "wb");

    if (file == NULL)
    {
        printf("\nError: Unable to save data.\n");
        return;
    }

    fwrite(&count,
           sizeof(int),
           1,
           file);

    fwrite(students,
           sizeof(struct Student),
           count,
           file);

    fclose(file);
}


/* ==================== LOAD ==================== */

int loadFromFile(struct Student students[], int *count)
{
    FILE *file;

    file = fopen(FILE_NAME, "rb");

    if (file == NULL)
    {
        *count = 0;
        return 0;
    }

    fread(count,
          sizeof(int),
          1,
          file);

    if (*count < 0 ||
        *count > MAX_STUDENTS)
    {
        *count = 0;

        fclose(file);

        return 0;
    }

    fread(students,
          sizeof(struct Student),
          *count,
          file);

    fclose(file);

    return 1;
}