#include "portal.h"

void init_semester(Semester *sem, int sem_num, const char *sem_name)
{
    sem->sem_number = sem_num;
    strcpy(sem->sem_name, sem_name);
    sem->course_count = 0;
    sem->course_capacity = 2;
    sem->courses = (Course *)malloc(sem->course_capacity * sizeof(Course));
}

int add_course_to_semester(Semester *sem, Course new_course)
{
    if (sem->course_count >= sem->course_capacity)
    {
        int new_cap = (sem->course_capacity == 0) ? 2 : (sem->course_capacity * 2);
        Course *temp = (Course *)realloc(sem->courses, new_cap * sizeof(Course));
        if (temp == NULL)
            return 0;

        sem->courses = temp;
        sem->course_capacity = new_cap;
    }

    sem->courses[sem->course_count] = new_course;
    sem->course_count++;
    return 1;
}

int remove_course_from_semester(Semester *sem, const char *course_code)
{
    for (int i = 0; i < sem->course_count; i++)
    {
        if (strcmp(sem->courses[i].code, course_code) == 0)
        {
            for (int j = i; j < sem->course_count - 1; j++)
            {
                sem->courses[j] = sem->courses[j + 1];
            }
            sem->course_count--;
            return 1;
        }
    }
    return 0;
}

void free_semester(Semester *sem)
{
    if (sem->courses != NULL)
    {
        free(sem->courses);
        sem->courses = NULL;
    }
    sem->course_count = 0;
    sem->course_capacity = 0;
}