#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int day, month, year;
} Date;

typedef struct {
    char bookTitle[60];
    char memberID[10];
    Date checkoutTime;
    int returnDueDays;
    Date dueDate;
} Checkout;

int isLeap(int year) {
    if (year % 400 == 0)
        return 1;
    if (year % 100 == 0)
        return 0;
    if (year % 4 == 0)
        return 1;
    return 0;
}

int daysInMonth(int month, int year) {
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (month == 2 && isLeap(year))
        return 29;

    return days[month - 1];
}

void calculateDueDate(Checkout *c) {
    c->dueDate = c->checkoutTime;

    while (c->returnDueDays > 0) {
        c->dueDate.day++;
        c->returnDueDays--;

        if (c->dueDate.day > daysInMonth(c->dueDate.month, c->dueDate.year)) {
            c->dueDate.day = 1;
            c->dueDate.month++;

            if (c->dueDate.month > 12) {
                c->dueDate.month = 1;
                c->dueDate.year++;
            }
        }
    }
}

int dateToDays(Date d) {
    int days = 0;
    int i;

    for (i = 1; i < d.year; i++) {
        if (isLeap(i))
            days += 366;
        else
            days += 365;
    }

    for (i = 1; i < d.month; i++)
        days += daysInMonth(i, d.year);

    days += d.day;

    return days;
}

int main() {
    Checkout *books;
    Checkout temp;
    Date today;
    int n = 0, choice, i, j, count, lateDays;
    char id[10];

    books = NULL;

    do {
        printf("\n1. Add checkout");
        printf("\n2. Return book");
        printf("\n3. Show overdue books");
        printf("\n4. Count books of member");
        printf("\n5. Display all books");
        printf("\n0. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            printf("Enter member ID: ");
            scanf("%s", temp.memberID);
            getchar();

            count = 0;

            for (i = 0; i < n; i++) {
                if (strcmp(books[i].memberID, temp.memberID) == 0)
                    count++;
            }

            if (count >= 3) {
                printf("Member already has 3 books\n");
            } else {
                printf("Enter book title: ");
                fgets(temp.bookTitle, 60, stdin);
                temp.bookTitle[strcspn(temp.bookTitle, "\n")] = '\0';

                printf("Enter checkout day month year: ");
                scanf("%d %d %d", &temp.checkoutTime.day,
                      &temp.checkoutTime.month, &temp.checkoutTime.year);

                printf("Enter return days: ");
                scanf("%d", &temp.returnDueDays);
                getchar();

                calculateDueDate(&temp);

                books = realloc(books, (n + 1) * sizeof(Checkout));

                books[n] = temp;
                n++;

                printf("Book checked out\n");
            }
        }

        else if (choice == 2) {
            printf("Enter member ID: ");
            scanf("%s", id);
            getchar();

            printf("Enter book title: ");
            fgets(temp.bookTitle, 60, stdin);
            temp.bookTitle[strcspn(temp.bookTitle, "\n")] = '\0';

            for (i = 0; i < n; i++) {
                if (strcmp(books[i].memberID, id) == 0 &&
                    strcmp(books[i].bookTitle, temp.bookTitle) == 0) {
                    break;
                }
            }

            if (i == n) {
                printf("Book not found\n");
            } else {
                for (j = i; j < n - 1; j++)
                    books[j] = books[j + 1];

                n--;

                if (n == 0) {
                    free(books);
                    books = NULL;
                } else {
                    books = realloc(books, n * sizeof(Checkout));
                }

                printf("Book returned\n");
            }
        }

        else if (choice == 3) {
            printf("Enter today's day month year: ");
            scanf("%d %d %d", &today.day, &today.month, &today.year);
            getchar();

            for (i = 0; i < n; i++) {
                lateDays = dateToDays(today) - dateToDays(books[i].dueDate);

                if (lateDays > 0) {
                    printf("\nBook: %s", books[i].bookTitle);
                    printf("\nMember: %s", books[i].memberID);
                    printf("\nLate days: %d", lateDays);
                    printf("\nFine: Rs. %f\n", lateDays * 20.0);
                }
            }
        }

        else if (choice == 4) {
            printf("Enter member ID: ");
            scanf("%s", id);
            getchar();

            count = 0;

            for (i = 0; i < n; i++) {
                if (strcmp(books[i].memberID, id) == 0)
                    count++;
            }

            printf("Books checked out: %d\n", count);
        }

        else if (choice == 5) {
            for (i = 0; i < n; i++) {
                printf("\nBook: %s", books[i].bookTitle);
                printf("\nMember ID: %s", books[i].memberID);
                printf("\nCheckout date: %d/%d/%d",
                       books[i].checkoutTime.day,
                       books[i].checkoutTime.month,
                       books[i].checkoutTime.year);
                printf("\nDue date: %d/%d/%d\n",
                       books[i].dueDate.day,
                       books[i].dueDate.month,
                       books[i].dueDate.year);
            }
        }

    } while (choice != 0);

    free(books);

    return 0;
}
