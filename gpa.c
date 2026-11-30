#include "portal.h"

int resolve_grade(Course *c)
{
    if (c->marks < 0.0f || c->marks > 100.0f)
    {
        return 0;
    }

    const float min_marks[10] = {80, 75, 70, 65, 60, 55, 50, 45, 40, 0};
    const float points[10] = {4.00f, 3.75f, 3.50f, 3.25f, 3.00f, 2.75f, 2.50f, 2.25f, 2.00f, 0.00f};
    const char *letters[10] = {"A+", "A", "A-", "B+", "B", "B-", "C+", "C", "D", "F"};

    for (int i = 0; i < 10; i++)
    {
        if (c->marks >= min_marks[i])
        {
            c->grade_point = points[i];
            strcpy(c->letter, letters[i]);
            return 1;
        }
    }
    return 0;
}

float calculate_sgpa(const Semester *sem)
{
    float weighted_sum = 0.0f;
    float total_credits = 0.0f;

    for (int i = 0; i < sem->course_count; i++)
    {
        weighted_sum += sem->courses[i].credits * sem->courses[i].grade_point;
        total_credits += sem->courses[i].credits;
    }

    if (total_credits == 0.0f)
        return 0.0f;
    return weighted_sum / total_credits;
}

float calculate_total_credits(const Student *s)
{
    float total = 0.0f;
    for (int i = 0; i < s->sem_count; i++)
    {
        for (int j = 0; j < s->semesters[i].course_count; j++)
        {
            total += s->semesters[i].courses[j].credits;
        }
    }
    return total;
}

float calculate_cgpa(const Student *s)
{
    float weighted_sum = 0.0f;
    float total_credits = 0.0f;

    for (int i = 0; i < s->sem_count; i++)
    {
        for (int j = 0; j < s->semesters[i].course_count; j++)
        {
            Course c = s->semesters[i].courses[j];
            weighted_sum += c.credits * c.grade_point;
            total_credits += c.credits;
        }
    }

    if (total_credits == 0.0f)
        return 0.0f;
    return weighted_sum / total_credits;
}

float simulate_target_cgpa(const Student *s, float target_cgpa, float upcoming_credits)
{
    if (upcoming_credits <= 0.0f)
        return -1.0f;

    float current_credits = calculate_total_credits(s);
    float current_points = calculate_cgpa(s) * current_credits;
    float required_total_points = target_cgpa * (current_credits + upcoming_credits);

    return (required_total_points - current_points) / upcoming_credits;
}