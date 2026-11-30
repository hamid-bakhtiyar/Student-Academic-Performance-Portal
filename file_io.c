#include "portal.h"

static void get_student_filename(const char *id, char *buffer, int size)
{
    snprintf(buffer, size, "%s_data.txt", id);
}

int register_student_account(const char *id, const char *name, const char *dept, const char *pin)
{
    FILE *fp = fopen(ACCOUNTS_FILE, "r");
    char line[256];

    if (fp != NULL)
    {
        char existing_id[20];
        while (fgets(line, sizeof(line), fp) != NULL)
        {
            if (sscanf(line, "%19[^|]|", existing_id) == 1)
            {
                if (strcmp(existing_id, id) == 0)
                {
                    fclose(fp);
                    return -2;
                }
            }
        }
        fclose(fp);
    }

    fp = fopen(ACCOUNTS_FILE, "a");
    if (fp == NULL)
        return 0;

    fprintf(fp, "%s|%s|%s|%s\n", id, name, dept, pin);
    fclose(fp);
    return 1;
}

int authenticate_student(const char *id, const char *pin, Student *logged_in_student)
{
    FILE *fp = fopen(ACCOUNTS_FILE, "r");
    if (fp == NULL)
        return 0;

    char line[256];
    char f_id[20], f_name[50], f_dept[30], f_pin[10];

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';
        if (sscanf(line, "%19[^|]|%49[^|]|%29[^|]|%9[^|]", f_id, f_name, f_dept, f_pin) == 4)
        {
            if (strcmp(f_id, id) == 0 && strcmp(f_pin, pin) == 0)
            {
                fclose(fp);
                init_student(logged_in_student, f_id, f_name, f_dept, f_pin);
                return 1;
            }
        }
    }

    fclose(fp);
    return 0;
}

int save_student_transcript(const Student *s)
{
    char filename[64];
    get_student_filename(s->id, filename, sizeof(filename));

    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
        return 0;

    fprintf(fp, "%d\n", s->sem_count);
    for (int i = 0; i < s->sem_count; i++)
    {
        Semester sem = s->semesters[i];
        fprintf(fp, "SEMESTER|%d|%s|%d\n", sem.sem_number, sem.sem_name, sem.course_count);
        for (int j = 0; j < sem.course_count; j++)
        {
            Course c = sem.courses[j];
            fprintf(fp, "COURSE|%s|%s|%.2f|%.2f\n", c.code, c.title, c.credits, c.marks);
        }
    }

    fclose(fp);
    return 1;
}

int load_student_transcript(Student *s)
{
    char filename[64];
    get_student_filename(s->id, filename, sizeof(filename));

    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
        return 0;

    char line[256];
    int saved_sems = 0;

    if (fgets(line, sizeof(line), fp) == NULL || sscanf(line, "%d", &saved_sems) != 1)
    {
        fclose(fp);
        return 0;
    }

    for (int i = 0; i < saved_sems; i++)
    {
        int sem_num = 0, c_count = 0;
        char sem_name[25];

        if (fgets(line, sizeof(line), fp) == NULL)
            break;
        if (sscanf(line, "SEMESTER|%d|%24[^|]|%d", &sem_num, sem_name, &c_count) != 3)
            continue;

        int sem_idx = add_semester_to_student(s, sem_num, sem_name);
        if (sem_idx < 0)
            continue;

        for (int j = 0; j < c_count; j++)
        {
            Course c;
            if (fgets(line, sizeof(line), fp) == NULL)
                break;
            if (sscanf(line, "COURSE|%14[^|]|%49[^|]|%f|%f",
                       c.code, c.title, &c.credits, &c.marks) == 4)
            {
                resolve_grade(&c);
                add_course_to_semester(&s->semesters[sem_idx], c);
            }
        }
    }

    fclose(fp);
    return 1;
}