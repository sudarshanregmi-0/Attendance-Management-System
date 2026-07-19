#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_STUDENTS 20 // Maximum number of students
#define DAYS_IN_WEEK 6  // Sunday to Friday
#define WEEKS 4         // 4 weeks of attendance tracking

// Typedef for attendance marking (P, A, L)
typedef char AttendanceStatus;

// Day names used in reports and menus
const char *dayNames[DAYS_IN_WEEK] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri"};

// Structure to store each student's data
struct Student
{
    int roll;                                         // Roll number
    char name[50];                                    // Full name
    AttendanceStatus attendance[WEEKS][DAYS_IN_WEEK]; // 2D array for weekly attendance
    float marks;                                      // Marks calculated from attendance
};

// Global student array and counters
struct Student students[MAX_STUDENTS];
int student_count = 0;

// Tracks which (week, day) attendance has already been marked
int attendanceMarked[WEEKS][DAYS_IN_WEEK] = {0};

// Initialize program with 10 students
void initializeStudents()
{
    char *names[10] = {
        "Sita Rai", "Ram Thapa", "Bina Sharma", "Amit Gurung", "Manoj Khadka",
        "Rita Tamang", "Kiran Adhikari", "Nisha Yadav", "Saroj Shrestha", "Anita Karki"};
    int rolls[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    for (int i = 0; i < 10; i++)
    {
        students[i].roll = rolls[i];
        strcpy(students[i].name, names[i]);

        // Set attendance to blank initially
        for (int w = 0; w < WEEKS; w++)
            for (int d = 0; d < DAYS_IN_WEEK; d++)
                students[i].attendance[w][d] = ' ';

        students[i].marks = 25.0; // Initial marks
        student_count++;
    }

    printf("Initialized 10 students.\n");
}

// Add a new student to the list (with duplicate roll number check)
void addStudent()
{
    if (student_count >= MAX_STUDENTS)
    {
        printf("Cannot add more. Max limit (%d) reached.\n", MAX_STUDENTS);
        return;
    }

    int roll;
    printf("Enter roll number for new student: ");
    scanf("%d", &roll);

    // Check for duplicate roll number
    for (int i = 0; i < student_count; i++)
    {
        if (students[i].roll == roll)
        {
            printf("Error: Roll number %d already exists!\n", roll);
            return;
        }
    }

    struct Student s;
    s.roll = roll;

    printf("Enter student name: ");
    scanf(" %[^\n]", s.name); // Read full line input

    // Initialize attendance and marks
    for (int w = 0; w < WEEKS; w++)
        for (int d = 0; d < DAYS_IN_WEEK; d++)
            s.attendance[w][d] = ' ';

    s.marks = 25.0;
    students[student_count] = s;
    student_count++;

    printf("Student '%s' added with Roll Number %d.\n", s.name, s.roll);
}

// Calculate marks based on attendance (deduct marks for absences and late)
void calculateMarks(struct Student *s)
{
    float absent_equiv = 0.0;

    for (int w = 0; w < WEEKS; w++)
    {
        for (int d = 0; d < DAYS_IN_WEEK; d++)
        {
            char status = s->attendance[w][d];

            // Absent deducts 1.0, Late deducts 1/3
            if (status == 'A' || status == 'a')
                absent_equiv += 1.0;
            else if (status == 'L' || status == 'l')
                absent_equiv += 1.0 / 3.0;
        }
    }

    s->marks = 25.0 - (1.25 * absent_equiv);
    if (s->marks < 0)
        s->marks = 0;
}

// Mark attendance for a given week and day (once only)
void markAttendance()
{
    int week, day;

    printf("\nEnter week number (1-%d): ", WEEKS);
    scanf("%d", &week);
    if (week < 1 || week > WEEKS)
    {
        printf("Invalid week number.\n");
        return;
    }

    printf("Select day:\n");
    for (int i = 0; i < DAYS_IN_WEEK; i++)
        printf("%d. %s\n", i + 1, dayNames[i]);

    printf("Enter day number (1-%d): ", DAYS_IN_WEEK);
    scanf("%d", &day);
    if (day < 1 || day > DAYS_IN_WEEK)
    {
        printf("Invalid day number.\n");
        return;
    }

    int w = week - 1;
    int d = day - 1;

    // Prevent duplicate marking
    if (attendanceMarked[w][d])
    {
        printf("Attendance for Week %d %s has already been marked.\n", week, dayNames[d]);
        return;
    }

    printf("\nMark attendance for Week %d %s (P = Present, A = Absent, L = Late):\n", week, dayNames[d]);

    // Input attendance for each student
    for (int i = 0; i < student_count; i++)
    {
        char status;
        printf("%s (Roll %d): ", students[i].name, students[i].roll);
        scanf(" %c", &status);

        // Validate and assign status
        if (status == 'P' || status == 'p' || status == 'A' || status == 'a' || status == 'L' || status == 'l')
            students[i].attendance[w][d] = status;
        else
        {
            printf("Invalid input. Marked Absent.\n");
            students[i].attendance[w][d] = 'A';
        }

        calculateMarks(&students[i]); // Update marks
    }

    attendanceMarked[w][d] = 1; // Mark attendance as completed
    printf("Attendance saved for Week %d %s.\n", week, dayNames[d]);
}

// Display a full report of attendance and marks
void displayReport()
{
    printf("\n--- Attendance Report ---\n");

    // Header row
    printf("%-5s %-15s |", "Roll", "Name");
    for (int w = 0; w < WEEKS; w++)
        printf(" Week %d                |", w + 1);
    printf(" Marks\n");

    // Separator
    for (int i = 0; i < 22 + WEEKS * (DAYS_IN_WEEK * 4 + 2); i++)
        printf("-");
    printf("\n");

    // Day headers
    printf("%-5s %-15s |", "", "");
    for (int w = 0; w < WEEKS; w++)
    {
        for (int d = 0; d < DAYS_IN_WEEK; d++)
            printf(" %s", dayNames[d]);
        printf(" |");
    }
    printf("\n");

    // Separator
    for (int i = 0; i < 22 + WEEKS * (DAYS_IN_WEEK * 4 + 2); i++)
        printf("-");
    printf("\n");

    // Student rows
    for (int i = 0; i < student_count; i++)
    {
        printf("%-5d %-15s |", students[i].roll, students[i].name);
        for (int w = 0; w < WEEKS; w++)
        {
            for (int d = 0; d < DAYS_IN_WEEK; d++)
            {
                char ch = students[i].attendance[w][d];
                if (ch == ' ')
                    ch = '-';
                printf("  %c", ch);
            }
            printf(" |");
        }
        printf(" %.2f\n", students[i].marks);
    }
}

// Search for a student by their name
void searchByName()
{
    char query[50];
    printf("\nEnter name to search: ");
    scanf(" %[^\n]", query);

    int found = 0;

    for (int i = 0; i < student_count; i++)
    {
        if (strcmp(students[i].name, query) == 0)
        {
            found = 1;
            printf("\nStudent Found:\n");
            printf("Roll: %d\n", students[i].roll);
            printf("Name: %s\n", students[i].name);
            printf("Marks: %.2f\n", students[i].marks);
            return;
        }
    }

    if (!found)
    {
        printf("Student '%s' not found.\n", query);
    }
}

// Save data to a binary file (students + attendanceMarked)
void saveToFile()
{
    FILE *fp = fopen("attendance.dat", "wb");
    if (!fp)
    {
        printf("Error saving file.\n");
        return;
    }

    fwrite(&student_count, sizeof(int), 1, fp);
    fwrite(students, sizeof(struct Student), student_count, fp);
    fwrite(attendanceMarked, sizeof(attendanceMarked), 1, fp); // Save which days are marked
    fclose(fp);
    printf("Data saved to attendance.dat\n");
}

// Load data from file or initialize if not found
void loadFromFile()
{
    FILE *fp = fopen("attendance.dat", "rb");
    if (!fp)
    {
        printf("No saved data. Initializing...\n");
        initializeStudents();
        return;
    }

    fread(&student_count, sizeof(int), 1, fp);
    fread(students, sizeof(struct Student), student_count, fp);
    fread(attendanceMarked, sizeof(attendanceMarked), 1, fp);
    fclose(fp);
    printf("Data loaded successfully.\n");
}

// Main program menu
int main()
{
    loadFromFile(); // Load saved student data

    int choice;
    do
    {
        // Display menu options
        printf("\n===== Attendance System Menu =====\n");
        printf("1. Mark Attendance\n");
        printf("2. Show Attendance Report\n");
        printf("3. Add New Student\n");
        printf("4. Search Student by Name\n");
        printf("5. Save to File\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        // Menu control flow
        switch (choice)
        {
        case 1:
            markAttendance();
            break;
        case 2:
            displayReport();
            break;
        case 3:
            addStudent();
            break;
        case 4:
            searchByName();
            break;
        case 5:
            saveToFile();
            break;
        case 6:
            printf("Goodbye!\n");
            break;
        default:
            printf("Invalid choice.\n");
        }
    } while (choice != 6);

    return 0;
}
