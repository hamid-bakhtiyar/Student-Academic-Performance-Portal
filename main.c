#include "portal.h"
#include <ctype.h>

void read_line(char *buffer, int size)
{
    if (fgets(buffer, size, stdin) != NULL)
    {
        buffer[strcspn(buffer, "\r\n")] = '\0';
    }
}

void to_uppercase(char *str)
{
    for (int i = 0; str[i]; i++)
    {
        str[i] = (char)toupper((unsigned char)str[i]);
    }
}

void print_semester_report(const Student *s, int sem_idx)
{
    Semester sem = s->semesters[sem_idx];
    printf("\n+-----------------------------------------------------------------------+\n");
    printf("| Semester %d: %-25s | Student: %-20s |\n", sem.sem_number, sem.sem_name, s->name);
    printf("+------------+--------------------------+--------+-------+--------------+\n");
    printf("| %-10s | %-24s | %-6s | %-5s | %-12s |\n",
           "Code", "Course Title", "Credit", "Point", "Letter Grade");
    printf("+------------+--------------------------+--------+-------+--------------+\n");

    if (sem.course_count == 0)
    {
        printf("| No courses added to this semester yet.                                |\n");
    }
    else
    {
        for (int i = 0; i < sem.course_count; i++)
        {
            Course c = sem.courses[i];
            printf("| %-10s | %-24.24s | %6.1f | %5.2f | %-12s |\n",
                   c.code, c.title, c.credits, c.grade_point, c.letter);
        }
    }
    printf("+------------+--------------------------+--------+-------+--------------+\n");
    printf("| Semester SGPA: %.2f                                                   |\n", calculate_sgpa(&sem));
    printf("+-----------------------------------------------------------------------+\n");
}

void print_full_transcript(const Student *s)
{
    printf("\n=========================================================================\n");
    printf(" OFFICIAL PERSONAL TRANSCRIPT\n");
    printf(" Name: %-28s | ID: %s\n", s->name, s->id);
    printf(" Dept: %-28s | Total Credits: %.1f | CGPA: %.2f\n",
           s->dept, calculate_total_credits(s), calculate_cgpa(s));
    printf("=========================================================================\n");

    if (s->sem_count == 0)
    {
        printf(" Your transcript is currently empty. Add courses from the menu.\n");
        printf("=========================================================================\n");
        return;
    }

    for (int i = 0; i < s->sem_count; i++)
    {
        print_semester_report(s, i);
    }
}

void student_dashboard(Student *s)
{
    char input[100];
    int choice = 0;

    while (1)
    {
        printf("\n====================================================\n");
        printf(" Welcome, %s (%s) | CGPA: %.2f | Credits: %.1f\n",
               s->name, s->id, calculate_cgpa(s), calculate_total_credits(s));
        printf("====================================================\n");
        printf(" 1. Add Course & Marks to a Semester\n");
        printf(" 2. View Specific Semester Result (SGPA)\n");
        printf(" 3. View My Full Academic Transcript (CGPA)\n");
        printf(" 4. Target CGPA Planner ('What-If' Simulator)\n");
        printf(" 5. Remove a Course\n");
        printf(" 6. Save & Logout\n");
        printf("----------------------------------------------------\n");
        printf(" Enter choice: ");

        read_line(input, sizeof(input));
        if (sscanf(input, "%d", &choice) != 1)
        {
            printf(" Invalid input. Enter a number from 1 to 6.\n");
            continue;
        }

        if (choice == 1)
        {
            int sem_num = 0;
            char sem_name[25];

            printf(" Enter Semester Number (e.g., 1, 2, 3): ");
            read_line(input, sizeof(input));
            if (sscanf(input, "%d", &sem_num) != 1 || sem_num <= 0)
            {
                printf(" Invalid semester number.\n");
                continue;
            }

            int sem_idx = find_semester_index(s, sem_num);
            if (sem_idx == -1)
            {
                printf(" New Semester! Enter Semester Title (e.g., Fall 2026): ");
                read_line(sem_name, sizeof(sem_name));
                sem_idx = add_semester_to_student(s, sem_num, sem_name);
                if (sem_idx == -1)
                {
                    printf(" Memory allocation error.\n");
                    continue;
                }
            }

            Course c;
            printf(" Enter Course Code (e.g., CSE1290): ");
            read_line(c.code, sizeof(c.code));
            to_uppercase(c.code);

            printf(" Enter Course Title: ");
            read_line(c.title, sizeof(c.title));

            printf(" Enter Course Credits (e.g., 3.0): ");
            read_line(input, sizeof(input));
            sscanf(input, "%f", &c.credits);

            printf(" Enter Obtained Marks (0 - 100): ");
            read_line(input, sizeof(input));
            sscanf(input, "%f", &c.marks);

            if (!resolve_grade(&c))
            {
                printf(" Invalid marks! Must be between 0 and 100.\n");
                continue;
            }

            if (add_course_to_semester(&s->semesters[sem_idx], c))
            {
                printf(" Saved %s (%s | %.2f) to Semester %d!\n",
                       c.code, c.letter, c.grade_point, sem_num);
            }
            else
            {
                printf(" Error adding course.\n");
            }
        }
        else if (choice == 2)
        {
            int sem_num = 0;
            printf(" Enter Semester Number to View: ");
            read_line(input, sizeof(input));
            sscanf(input, "%d", &sem_num);

            int sem_idx = find_semester_index(s, sem_num);
            if (sem_idx == -1)
            {
                printf(" No records found for Semester %d.\n", sem_num);
            }
            else
            {
                print_semester_report(s, sem_idx);
            }
        }
        else if (choice == 3)
        {
            print_full_transcript(s);
        }
        else if (choice == 4)
        {
            float target = 0.0f, next_credits = 0.0f;
            printf("\n --- Target CGPA Planner ---\n");
            printf(" Current CGPA: %.2f | Completed Credits: %.1f\n",
                   calculate_cgpa(s), calculate_total_credits(s));
            printf(" Enter Desired Target CGPA (e.g., 3.80): ");
            read_line(input, sizeof(input));
            sscanf(input, "%f", &target);

            printf(" Enter Credits You Are Taking Next Semester (e.g., 15.0): ");
            read_line(input, sizeof(input));
            sscanf(input, "%f", &next_credits);

            float needed = simulate_target_cgpa(s, target, next_credits);
            if (needed < 0.0f)
            {
                printf(" Invalid credit value.\n");
            }
            else if (needed > 4.00f)
            {
                printf(" Required SGPA: %.2f -> Not possible in one semester (max is 4.00).\n", needed);
            }
            else if (needed <= 0.00f)
            {
                printf(" You have already exceeded your target CGPA!\n");
            }
            else
            {
                printf(" You need an average SGPA of %.2f across %.1f credits to reach %.2f CGPA.\n",
                       needed, next_credits, target);
            }
        }
        else if (choice == 5)
        {
            int sem_num = 0;
            char code[15];
            printf(" Enter Semester Number: ");
            read_line(input, sizeof(input));
            sscanf(input, "%d", &sem_num);

            int sem_idx = find_semester_index(s, sem_num);
            if (sem_idx == -1)
            {
                printf(" Semester %d not found.\n", sem_num);
                continue;
            }

            printf(" Enter Course Code to Remove: ");
            read_line(code, sizeof(code));
            to_uppercase(code);

            if (remove_course_from_semester(&s->semesters[sem_idx], code))
            {
                printf(" Course '%s' removed from Semester %d.\n", code, sem_num);
            }
            else
            {
                printf(" Course '%s' not found in Semester %d.\n", code, sem_num);
            }
        }
        else if (choice == 6)
        {
            if (save_student_transcript(s))
            {
                printf(" Personal transcript saved to '%s_data.txt'.\n", s->id);
            }
            else
            {
                printf(" Warning: Could not save transcript file.\n");
            }
            free_student(s);
            printf(" Logged out securely.\n");
            break;
        }
        else
        {
            printf(" Invalid option. Choose 1-6.\n");
        }
    }
}

int main(void)
{
    char input[100];
    int choice = 0;

    while (1)
    {
        printf("\n====================================================\n");
        printf("   STUDENT ACADEMIC PERFORMANCE PORTAL (SAPP)\n");
        printf("====================================================\n");
        printf(" 1. Student Login (Student ID + PIN)\n");
        printf(" 2. Create New Student Account\n");
        printf(" 3. Exit Portal\n");
        printf("----------------------------------------------------\n");
        printf(" Enter choice: ");

        read_line(input, sizeof(input));
        if (sscanf(input, "%d", &choice) != 1)
        {
            printf(" Invalid input. Enter 1, 2, or 3.\n");
            continue;
        }

        if (choice == 1)
        {
            char id[20], pin[10];
            printf(" Enter Student ID: ");
            read_line(id, sizeof(id));
            printf(" Enter 4-Digit PIN: ");
            read_line(pin, sizeof(pin));

            Student current_student;
            if (authenticate_student(id, pin, &current_student))
            {
                load_student_transcript(&current_student);
                student_dashboard(&current_student);
            }
            else
            {
                printf(" Login Failed: Invalid Student ID or PIN.\n");
            }
        }
        else if (choice == 2)
        {
            char id[20], name[50], dept[30], pin[10];
            printf(" Enter New Student ID: ");
            read_line(id, sizeof(id));
            printf(" Enter Full Name: ");
            read_line(name, sizeof(name));
            printf(" Enter Department (e.g., CSE): ");
            read_line(dept, sizeof(dept));
            printf(" Set a 4-Digit PIN: ");
            read_line(pin, sizeof(pin));

            int res = register_student_account(id, name, dept, pin);
            if (res == 1)
            {
                printf(" Account created! You can now log in with ID '%s'.\n", id);
            }
            else if (res == -2)
            {
                printf(" Error: Student ID '%s' is already registered.\n", id);
            }
            else
            {
                printf(" Error: Could not write to accounts file.\n");
            }
        }
        else if (choice == 3)
        {
            printf(" Exiting SAPP. Goodbye!\n");
            break;
        }
        else
        {
            printf(" Invalid option. Enter 1, 2, or 3.\n");
        }
    }

    return 0;
}