#include <stdio.h>
#include <stdlib.h>

#define OVERDUE 1

union Member
{
    char type;
};

struct Library
{
    int id, days, status;
    char borrower[30], book[30];
    float fine;
    union Member member;
};

/* Recursive Fine Calculation */
int calculateFine(int days)
{
    if (days <= 0)
        return 0;

    return 5 + calculateFine(days - 1);
}

/* Function using Pointer */
void calculate(struct Library *p)
{
    p->fine = calculateFine(p->days);
    p->status = 0;

    if (p->days > 0)
        p->status |= OVERDUE;
}

int main()
{
    struct Library *p;
    FILE *fp;
    int n, i;
    float total = 0;

    printf("LIBRARY LOAN MANAGEMENT SYSTEM\n");

    printf("Enter number of records: ");
    scanf("%d", &n);

    if (n <= 0 || n > 30)
    {
        printf("Invalid input");
        return 0;
    }

    p = (struct Library *)
        malloc(n * sizeof(struct Library));

    if (p == NULL)
    {
        printf("Memory allocation failed");
        return 0;
    }

    for (i = 0; i < n; i++)
    {
        printf("\nEnter borrower ID: ");
        scanf("%d", &p[i].id);

        printf("Enter borrower name: ");
        scanf("%29s", p[i].borrower);

        printf("Enter book name: ");
        scanf("%29s", p[i].book);

        printf("Enter membership type (S/P): ");
        scanf(" %c", &p[i].member.type);

        printf("Enter overdue days: ");
        scanf("%d", &p[i].days);

        if (p[i].days < 0)
        {
            printf("Invalid days");
            free(p);
            return 0;
        }

        calculate(&p[i]);
        total = total + p[i].fine;
    }

    fp = fopen("library_report.txt", "w");

    if (fp == NULL)
    {
        printf("File opening failed");
        free(p);
        return 0;
    }

    printf("\n--- LIBRARY REPORT ---\n");

    for (i = 0; i < n; i++)
    {
        printf("\nID: %d", p[i].id);
        printf("\nBorrower: %s", p[i].borrower);
        printf("\nBook: %s", p[i].book);
        printf("\nFine: Rs.%d", (int)p[i].fine);

        if (p[i].status & OVERDUE)
            printf("\nStatus: OVERDUE\n");
        else
            printf("\nStatus: ON TIME\n");

        fprintf(fp, "%d %s %s %.2f %s\n",
                p[i].id, p[i].borrower,
                p[i].book, p[i].fine,
                (p[i].status & OVERDUE) ?
                "OVERDUE" : "ON TIME");
    }

    printf("\nTotal Fine = Rs.%.2f", total);
    fprintf(fp, "Total Fine = Rs.%.2f", total);

    fclose(fp);
    free(p);

    printf("\nReport saved successfully.");

    return 0;}
LIBRARY LOAN MANAGEMENT SYSTEM
Enter number of records: 2

Enter borrower ID: 101
Enter borrower name: Arun
Enter book name: CProgramming
Enter membership type (S/P): S
Enter overdue days: 3

Enter borrower ID: 102
Enter borrower name: Priya
Enter book name: Python
Enter membership type (S/P): P
Enter overdue days: 0

--- LIBRARY REPORT ---

ID: 101
Borrower: Arun
Book: CProgramming
Fine: Rs.15
Status: OVERDUE

ID: 102
Borrower: Priya
Book: Python
Fine: Rs.0
Status: ON TIME

Total Fine = Rs.15.00
Report saved successfully.
