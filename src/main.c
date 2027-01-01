#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 100

struct Student
{
    int rollNumber;
    char name[50];
    int age;
    float marks[5];
};

struct Student students[MAX_STUDENTS];

int studentCount = 0;

// Function declarations
void addStudent();
void displayStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void calculateResult();
void sortStudents();
void displayClassStatistics();
void searchStudentByName();
void saveStudents();
void loadStudents();

int main()
{
    int choice;

    loadStudents();

    do
    {
        printf("\n");
        printf("========================================\n");
        printf("       STUDENT RECORD MANAGEMENT\n");
        printf("========================================\n");

        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Calculate Student Result\n");
        printf("7. Sort Students\n");
        printf("8. Display Class Statistics\n");
        printf("9. Search Student by Name\n");
        printf("10. Exit\n");

        printf("----------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input! Please enter a number.\n");

            while (getchar() != '\n');

            choice = 0;
            continue;
        }

        switch (choice)
        {
            case 1:
                addStudent();
                saveStudents();
                break;

            case 2:
                displayStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                saveStudents();
                break;

            case 5:
                deleteStudent();
                saveStudents();
                break;

            case 6:
                calculateResult();
                break;

            case 7:
                sortStudents();
                break;

            case 8:
                displayClassStatistics();
                break;

            case 9:
                searchStudentByName();
                break;

            case 10:
                printf("\nExiting Student Record Management System...\n");
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }

    } while (choice != 10);

    return 0;
}

// Add Student Function
void addStudent()
{
    struct Student newStudent;

    if (studentCount >= MAX_STUDENTS)
    {
        printf("Student storage is full!\n");
        return;
    }

    printf("\n========== ADD STUDENT ==========\n");

    int duplicate;

    do
    {
        duplicate = 0;

        printf("Enter Roll Number: ");

        if (scanf("%d", &newStudent.rollNumber) != 1)
        {
            int ch;

            printf("Invalid input! Please enter a number.\n");

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
            }

            newStudent.rollNumber = -1;
            continue;
        }

        if (newStudent.rollNumber <= 0)
        {
            printf("Roll number must be greater than 0!\n");
            continue;
        }

        // Check for duplicate roll number
        for (int i = 0; i < studentCount; i++)
        {
            if (students[i].rollNumber == newStudent.rollNumber)
            {
                duplicate = 1;
                printf("Roll number already exists! Try another.\n");
                break;
            }
        }

    } while (newStudent.rollNumber <= 0 || duplicate);


    while (getchar() != '\n');

    int validName;

    do
    {
        validName = 1;
        int hasLetter = 0;

        printf("Enter Student Name: ");

        if (fgets(newStudent.name, sizeof(newStudent.name), stdin) == NULL)
        {
            printf("Failed to read name!\n");
            return;
        }

        newStudent.name[strcspn(newStudent.name, "\n")] = '\0';

        for (int j = 0; newStudent.name[j] != '\0'; j++)
        {
            if (isalpha((unsigned char)newStudent.name[j]))
            {
                hasLetter = 1;
            }
            else if (newStudent.name[j] != ' ')
            {
                validName = 0;
                break;
            }
        }

        if (hasLetter == 0)
        {
            validName = 0;
        }

        if (validName == 0)
        {
            printf("Invalid name! Please use letters and spaces only.\n");
        }

    } while (validName == 0);

    do
    {
        printf("Enter Age (1-100): ");

        if (scanf("%d", &newStudent.age) != 1)
        {
            int ch;
            printf("Invalid input! Please enter a number.\n");

            while ((ch = getchar()) != '\n' && ch != EOF)

            newStudent.age = -1;
            continue;
        }

        if (newStudent.age < 1 || newStudent.age > 100)
        {
            printf("Age must be between 1 and 100!\n");
        }

    } while (newStudent.age < 1 || newStudent.age > 100);

    printf("\nEnter Marks for 5 Subjects:\n");

    
    for (int i = 0; i < 5; i++)
    {
        do
        {
            printf("Enter marks for subject %d (0-100): ", i + 1);

            if (scanf("%f", &newStudent.marks[i]) != 1)
            {
                int ch;

                printf("Invalid input! Please enter a number.\n");

                while ((ch = getchar()) != '\n' && ch != EOF){}

                newStudent.marks[i] = -1;
                continue;
            }

            if (newStudent.marks[i] < 0 ||
                newStudent.marks[i] > 100)
            {
                printf("Marks must be between 0 and 100!\n");
            }

        } while (newStudent.marks[i] < 0 ||
                 newStudent.marks[i] > 100);
    }

    students[studentCount] = newStudent;

    studentCount++;

    printf("\nStudent added successfully!\n");
}

// Display Students Function
void displayStudents()
{
    if (studentCount == 0)
    {
        printf("\nNo student records available!\n");
        return;
    }

    printf("\n========== STUDENT RECORDS ==========\n");

    printf("%-10s %-20s %-8s\n", "Roll No.", "Name", "Age");

    printf("--------------------------------------------\n");

    for (int i = 0; i < studentCount; i++)
    {
        printf("%-10d %-20s %-8d\n",
               students[i].rollNumber,
               students[i].name,
               students[i].age);
    }

    printf("--------------------------------------------\n");
    printf("Total Students: %d\n", studentCount);
}


// Search Student Function
void searchStudent()
{
    int rollNumber;
    int found = 0;

    if (studentCount == 0)
    {
        printf("\nNo student records available!\n");
        return;
    }

    printf("\n========== SEARCH STUDENT ==========\n");

    printf("Enter Roll Number to Search: ");

    if (scanf("%d", &rollNumber) != 1)
    {
        printf("Invalid roll number!\n");

        while (getchar() != '\n');

        return;
    }

    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].rollNumber == rollNumber)
        {
            printf("\nStudent Found!\n");

            printf("------------------------------------\n");

            printf("Roll Number: %d\n", students[i].rollNumber);

            printf("Name: %s\n", students[i].name);

            printf("Age: %d\n", students[i].age);

            printf("\nMarks:\n");

            for (int j = 0; j < 5; j++)
            {
                printf("Subject %d: %.2f\n",
                       j + 1,
                       students[i].marks[j]);
            }

            printf("------------------------------------\n");

            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("\nStudent with Roll Number %d not found!\n",
               rollNumber);
    }
}


void updateStudent()
{
    int rollNumber;
    int found = 0;

    if (studentCount == 0)
    {
        printf("\nNo student records available!\n");
        return;
    }

    printf("\n========== UPDATE STUDENT ==========\n");

    printf("Enter Roll Number: ");

    if (scanf("%d", &rollNumber) != 1)
    {
        printf("Invalid roll number!\n");

        while (getchar() != '\n');

        return;
    }

    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].rollNumber == rollNumber)
        {
            found = 1;

            printf("\nStudent Found!\n");
            printf("Current Name: %s\n", students[i].name);

            while (getchar() != '\n');

            int validName;

            do
            {
                validName = 1;
                int hasLetter = 0;

                printf("\nEnter New Name: ");

                if (fgets(students[i].name,
                        sizeof(students[i].name), stdin) == NULL)
                {
                    printf("Failed to read name!\n");
                    return;
                }

                students[i].name[
                    strcspn(students[i].name, "\n")
                ] = '\0';

                for (int j = 0; students[i].name[j] != '\0'; j++)
                {
                    if (isalpha((unsigned char)students[i].name[j]))
                    {
                        hasLetter = 1;
                    }
                    else if (students[i].name[j] != ' ')
                    {
                        validName = 0;
                        break;
                    }
                }

                if (hasLetter == 0)
                {
                    validName = 0;
                }

                if (validName == 0)
                {
                    printf("Invalid name! Please use letters and spaces only.\n");
                }

            } while (validName == 0);

            do
            {
                printf("Enter New Age (1-100): ");

                if (scanf("%d", &students[i].age) != 1)
                {
                    int ch;

                    printf("Invalid input! Please enter a number.\n");

                    while ((ch = getchar()) != '\n' && ch != EOF)
                    {
                    }

                    students[i].age = -1;
                    continue;
                }

                if (students[i].age < 1 || students[i].age > 100)
                {
                    printf("Age must be between 1 and 100!\n");
                }

            } while (students[i].age < 1 || students[i].age > 100);

            printf("\nEnter New Marks:\n");

            for (int j = 0; j < 5; j++)
            {
                do
                {
                    printf("Enter marks for subject %d (0-100): ", j + 1);

                    if (scanf("%f", &students[i].marks[j]) != 1)
                    {
                        printf("Invalid input! Please enter a number.\n");

                        while (getchar() != '\n');

                        students[i].marks[j] = -1;
                        continue;
                    }

                    if (students[i].marks[j] < 0 ||
                        students[i].marks[j] > 100)
                    {
                        printf("Marks must be between 0 and 100!\n");
                    }

                } while (students[i].marks[j] < 0 ||
                        students[i].marks[j] > 100);
            }

            printf("\nStudent updated successfully!\n");

            break;
        }
    }

    if (found == 0)
    {
        printf("\nStudent not found!\n");
    }
}


void deleteStudent()
{
    int rollNumber;
    int found = 0;

    if (studentCount == 0)
    {
        printf("\nNo student records available!\n");
        return;
    }

    printf("\n========== DELETE STUDENT ==========\n");

    printf("Enter Roll Number to Delete: ");

    if (scanf("%d", &rollNumber) != 1)
    {
        printf("Invalid roll number!\n");

        while (getchar() != '\n');

        return;
    }

    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].rollNumber == rollNumber)
        {
            found = 1;

            printf("\nStudent Found: %s\n", students[i].name);

            // Shift remaining records to the left
            for (int j = i; j < studentCount - 1; j++)
            {
                students[j] = students[j + 1];
            }

            studentCount--;

            printf("\nStudent deleted successfully!\n");

            break;
        }
    }

    if (found == 0)
    {
        printf("\nStudent with Roll Number %d not found!\n",
               rollNumber);
    }
}


void calculateResult()
{
    int rollNumber;
    int found = 0;

    float total = 0;
    float average;
    float percentage;
    char grade;

    if (studentCount == 0)
    {
        printf("\nNo student records available!\n");
        return;
    }

    printf("\n========== STUDENT RESULT ==========\n");

    printf("Enter Roll Number: ");

    if (scanf("%d", &rollNumber) != 1)
    {
        printf("Invalid roll number!\n");

        while (getchar() != '\n');

        return;
    }

    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].rollNumber == rollNumber)
        {
            found = 1;

            // Calculate total marks
            for (int j = 0; j < 5; j++)
            {
                total += students[i].marks[j];
            }

            // Calculate average and percentage
            average = total / 5.0;
            percentage = (total / 500.0) * 100;

            // Calculate grade
            if (percentage >= 90)
                grade = 'A';
            else if (percentage >= 80)
                grade = 'B';
            else if (percentage >= 70)
                grade = 'C';
            else if (percentage >= 60)
                grade = 'D';
            else
                grade = 'F';

            // Display result
            printf("\n========== RESULT REPORT ==========\n");

            printf("Roll Number : %d\n",
                   students[i].rollNumber);

            printf("Student Name: %s\n",
                   students[i].name);

            printf("-----------------------------------\n");

            for (int j = 0; j < 5; j++)
            {
                printf("Subject %d: %.2f / 100\n",
                       j + 1,
                       students[i].marks[j]);
            }

            printf("-----------------------------------\n");

            printf("Total Marks : %.2f / 500\n", total);

            printf("Average     : %.2f\n", average);

            printf("Percentage  : %.2f%%\n", percentage);

            printf("Grade       : %c\n", grade);

            printf("===================================\n");

            // Generate individual student report
            char filename[100];

            snprintf(filename, sizeof(filename),
                    "reports/student_%d.txt",
                    students[i].rollNumber);

            FILE *report = fopen(filename, "w");

            if (report == NULL)
            {
                printf("\nError: Unable to generate student report!\n");
            }
            else
            {
                int reportFailed = 0;

                if (fprintf(report, "========== STUDENT RESULT REPORT ==========\n") < 0 ||
                    fprintf(report, "Roll Number : %d\n", students[i].rollNumber) < 0 ||
                    fprintf(report, "Student Name: %s\n", students[i].name) < 0 ||
                    fprintf(report, "Age         : %d\n", students[i].age) < 0 ||
                    fprintf(report, "-------------------------------------------\n") < 0)
                {
                    reportFailed = 1;
                }

                for (int j = 0; j < 5 && reportFailed == 0; j++)
                {
                    if (fprintf(report, "Subject %d: %.2f / 100\n",
                                j + 1, students[i].marks[j]) < 0)
                    {
                        reportFailed = 1;
                    }
                }

                if (reportFailed == 0)
                {
                    if (fprintf(report,
                                "-------------------------------------------\n"
                                "Total Marks : %.2f / 500\n"
                                "Average     : %.2f\n"
                                "Percentage  : %.2f%%\n"
                                "Grade       : %c\n"
                                "Status      : %s\n"
                                "===========================================\n",
                                total, average, percentage, grade,
                                grade == 'F' ? "Fail" : "Pass") < 0)
                    {
                        reportFailed = 1;
                    }
                }

                if (fclose(report) != 0)
                {
                    reportFailed = 1;
                }

                if (reportFailed)
                {
                    printf("\nError: Could not write the complete student report!\n");
                }
                else
                {
                    printf("\nStudent report generated successfully!\n");
                    printf("File: %s\n", filename);
                }
            }

            break;

        }
    }

    if (found == 0)
    {
        printf("\nStudent not found!\n");
    }
}

void sortStudents()
{
    struct Student temp;
    float total1, total2;

    if (studentCount == 0) {
        printf("\nNo student records available!\n");
        return;
    }

    // Sort students by total marks (highest first)
    for (int i = 0; i < studentCount - 1; i++) {
        for (int j = 0; j < studentCount - i - 1; j++) {

            total1 = 0;
            total2 = 0;

            for (int k = 0; k < 5; k++) {
                total1 += students[j].marks[k];
                total2 += students[j + 1].marks[k];
            }

            if (total1 < total2) {
                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    printf("\n========== STUDENTS SORTED BY MARKS ==========\n");

    for (int i = 0; i < studentCount; i++) {
        float total = 0;

        for (int j = 0; j < 5; j++) {
            total += students[i].marks[j];
        }

        printf("\nRank: %d", i + 1);
        printf("\nRoll Number: %d", students[i].rollNumber);
        printf("\nName: %s", students[i].name);
        printf("\nTotal Marks: %.2f / 500", total);
        printf("\n-----------------------------------\n");
    }
}

void displayClassStatistics()
{
    if (studentCount == 0)
    {
        printf("\nNo student records available!\n");
        return;
    }

    float classTotal = 0;
    float highestTotal = -1;
    float lowestTotal = 2501;

    int topperIndex = 0;
    int lowestIndex = 0;

    for (int i = 0; i < studentCount; i++)
    {
        float total = 0;

        for (int j = 0; j < 5; j++)
        {
            total += students[i].marks[j];
        }

        classTotal += total;

        if (total > highestTotal)
        {
            highestTotal = total;
            topperIndex = i;
        }

        if (total < lowestTotal)
        {
            lowestTotal = total;
            lowestIndex = i;
        }
    }

    printf("\n========== CLASS STATISTICS ==========\n");

    printf("\nTotal Students: %d", studentCount);

    printf("\nClass Average: %.2f / 500",
           classTotal / studentCount);

    printf("\nClass Average Percentage: %.2f%%",
           (classTotal / studentCount) / 5);

    printf("\n\n========== CLASS TOPPER ==========\n");

    printf("\nName: %s", students[topperIndex].name);
    printf("\nRoll Number: %d", students[topperIndex].rollNumber);
    printf("\nTotal Marks: %.2f / 500", highestTotal);

    printf("\n\n========== LOWEST SCORER ==========\n");

    printf("\nName: %s", students[lowestIndex].name);
    printf("\nRoll Number: %d", students[lowestIndex].rollNumber);
    printf("\nTotal Marks: %.2f / 500", lowestTotal);

    printf("\n=====================================\n");
}

void searchStudentByName()
{
    char searchName[50];
    int found = 0;

    if (studentCount == 0)
    {
        printf("\nNo student records available!\n");
        return;
    }

    printf("\nEnter student name to search: ");

    while (getchar() != '\n');

    fgets(searchName, sizeof(searchName), stdin);
    searchName[strcspn(searchName, "\n")] = '\0';

    for (int i = 0; i < studentCount; i++)
    {
        if (strcmp(students[i].name, searchName) == 0)
        {
            printf("\nStudent Found!");
            printf("\nRoll Number: %d", students[i].rollNumber);
            printf("\nName: %s", students[i].name);
            printf("\nAge: %d", students[i].age);

            printf("\nMarks: ");

            for (int j = 0; j < 5; j++)
            {
                printf("%.2f ", students[i].marks[j]);
            }

            printf("\n");
            found = 1;
        }
    }

    if (!found)
    {
        printf("\nStudent not found!\n");
    }
}


void saveStudents()
{
    FILE *file = fopen("data/students.dat", "wb");

    if (file == NULL)
    {
        printf("\nError: Unable to open student records file for saving!\n");
        return;
    }

    // Check whether studentCount is valid
    if (studentCount < 0 || studentCount > MAX_STUDENTS)
    {
        printf("\nError: Invalid student record count!\n");
        fclose(file);
        return;
    }

    int writeFailed = 0;

    // Save the number of students
    if (fwrite(&studentCount, sizeof(int), 1, file) != 1)
    {
        writeFailed = 1;
    }

    // Save student records
    if (writeFailed == 0 && studentCount > 0)
    {
        if (fwrite(students, sizeof(struct Student),
            (size_t)studentCount, file) != (size_t)studentCount)
        {
            writeFailed = 1;
        }
    }

    // Check whether closing the file succeeds
    if (fclose(file) != 0)
    {
        writeFailed = 1;
    }

    if (writeFailed == 1)
    {
        printf("\nError: Failed to save student records completely!\n");
    }
    else
    {
        printf("\nStudent records saved successfully!\n");
    }
}

void loadStudents()
{
    FILE *file = fopen("data/students.dat", "rb");

    if (file == NULL)
    {
        // First run: no saved file exists yet.
        studentCount = 0;
        return;
    }

    int savedCount;

    // Read and validate the saved student count.
    if (fread(&savedCount, sizeof(int), 1, file) != 1 ||
        savedCount < 0 || savedCount > MAX_STUDENTS)
    {
        printf("\nWarning: Invalid or corrupted data file!\n");
        studentCount = 0;
        fclose(file);
        return;
    }

    // Temporary array prevents partially loaded records
    // from changing the actual student array.
    struct Student tempStudents[MAX_STUDENTS];

    // Read student records into the temporary array.
    if (savedCount > 0)
    {
        if (fread(tempStudents, sizeof(struct Student),
                  savedCount, file) != (size_t)savedCount)
        {
            printf("\nWarning: Could not read all student records!\n");
            studentCount = 0;
            fclose(file);
            return;
        }
    }

    // Check whether closing the file succeeds.
    if (fclose(file) != 0)
    {
        printf("\nWarning: Error while closing student records file!\n");
        studentCount = 0;
        return;
    }

    // Copy records only after successful reading.
    for (int i = 0; i < savedCount; i++)
    {
        students[i] = tempStudents[i];
    }

    studentCount = savedCount;

    printf("\n%d student record(s) loaded successfully!\n", studentCount);
}
