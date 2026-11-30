#ifndef PORTAL_H
#define PORTAL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ACCOUNTS_FILE "sapp_accounts.txt"

typedef struct
{
    char code[15];
    char title[50];
    float credits;
    float marks;
    float grade_point;
    char letter[4];
} Course;

typedef struct
{
    int sem_number;
    char sem_name[25];
    Course *courses;
    int course_count;
    int course_capacity;
} Semester;

typedef struct
{
    char id[20];
    char name[50];
    char dept[30];
    char pin[10];
    Semester *semesters;
    int sem_count;
    int sem_capacity;
} Student;

int resolve_grade(Course *c);
float calculate_sgpa(const Semester *sem);
float calculate_cgpa(const Student *s);
float calculate_total_credits(const Student *s);
float simulate_target_cgpa(const Student *s, float target_cgpa, float upcoming_credits);

void init_semester(Semester *sem, int sem_num, const char *sem_name);
int add_course_to_semester(Semester *sem, Course new_course);
int remove_course_from_semester(Semester *sem, const char *course_code);
void free_semester(Semester *sem);

void init_student(Student *s, const char *id, const char *name, const char *dept, const char *pin);
int find_semester_index(const Student *s, int sem_number);
int add_semester_to_student(Student *s, int sem_number, const char *sem_name);
void free_student(Student *s);

int register_student_account(const char *id, const char *name, const char *dept, const char *pin);
int authenticate_student(const char *id, const char *pin, Student *logged_in_student);
int save_student_transcript(const Student *s);
int load_student_transcript(Student *s);

#endif