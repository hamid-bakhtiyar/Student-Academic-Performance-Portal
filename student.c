#include "portal.h"

void init_student(Student *s, const char *id, const char *name, const char *dept, const char *pin)
{
    strcpy(s->id, id);
    strcpy(s->name, name);
    strcpy(s->dept, dept);
    strcpy(s->pin, pin);
    s->sem_count = 0;
    s->sem_capacity = 2;
    s->semesters = (Semester *)malloc(s->sem_capacity * sizeof(Semester));
}

int find_semester_index(const Student *s, int sem_number)
{
    for (int i = 0; i < s->sem_count; i++)
    {
        if (s->semesters[i].sem_number == sem_number)
        {
            return i;
        }
    }
    return -1;
}

int add_semester_to_student(Student *s, int sem_number, const char *sem_name)
{
    int existing = find_semester_index(s, sem_number);
    if (existing != -1)
    {
        return existing;
    }

    if (s->sem_count >= s->sem_capacity)
    {
        int new_cap = (s->sem_capacity == 0) ? 2 : (s->sem_capacity * 2);
        Semester *temp = (Semester *)realloc(s->semesters, new_cap * sizeof(Semester));
        if (temp == NULL)
            return -1;

        s->semesters = temp;
        s->sem_capacity = new_cap;
    }

    int idx = s->sem_count;
    init_semester(&s->semesters[idx], sem_number, sem_name);
    s->sem_count++;
    return idx;
}

void free_student(Student *s)
{
    if (s->semesters != NULL)
    {
        for (int i = 0; i < s->sem_count; i++)
        {
            free_semester(&s->semesters[i]);
        }
        free(s->semesters);
        s->semesters = NULL;
    }
    s->sem_count = 0;
    s->sem_capacity = 0;
}