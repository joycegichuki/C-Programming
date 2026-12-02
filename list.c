#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct date {
    int year;
    int month;
    int day;
};

struct student {
    int number;
    char name[10];
    double grade;
    struct date *birthday;
    struct student *next;
};

struct student *create_student(int number, char name[], double grade,
                               int year, int month, int day)
{
    struct student *s = malloc(sizeof(struct student));
    s->birthday = malloc(sizeof(struct date));

    s->number = number;
    strcpy(s->name, name);
    s->grade = grade;

    s->birthday->year = year;
    s->birthday->month = month;
    s->birthday->day = day;

    s->next = NULL;

    return s;
}

int main(void)
{
    struct student *head, *p, *best;
    double total = 0.0;
    double average;
    int count = 0;

    /* Make the first three students */
    head = create_student(202611111, "Park", 3.42, 2005, 3, 15);
    head->next = create_student(202622222, "Kim", 4.31, 2004, 11, 2);
    head->next->next = create_student(202633333, "Lee", 2.98, 2006, 7, 21);

    /* Make the fourth student */
    p = create_student(0, "", 0.0, 0, 0, 0);

    scanf("%d %9s %lf", &p->number, p->name, &p->grade);
    scanf("%d %d %d",
          &p->birthday->year,
          &p->birthday->month,
          &p->birthday->day);

    head->next->next->next = p;

    /* Traverse the linked list */
    best = head;

    for (p = head; p != NULL; p = p->next) {
        count++;

        printf("Student %d: %d %s %.2f %04d-%02d-%02d\n",
               count,
               p->number,
               p->name,
               p->grade,
               p->birthday->year,
               p->birthday->month,
               p->birthday->day);

        total += p->grade;

        if (p->grade > best->grade) {
            best = p;
        }
    }

    average = total / count;

    printf("Total: %.2f\n", total);
    printf("Average: %.2f\n", average);
    printf("Best: %s\n", best->name);

    /* Free all allocated memory */
    p = head;

    while (p != NULL) {
        struct student *next = p->next;

        free(p->birthday);
        free(p);

        p = next;
    }

    return 0;
}