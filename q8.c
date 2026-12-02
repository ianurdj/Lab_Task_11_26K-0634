#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char customerName[50];
    char carType;
    int duration;
    char unit;
    float totalCost;
} Rental;

int main() {
    Rental *rentals;
    Rental temp;
    Rental *p;
    int n = 0, choice, i;
    int hours, totalHours = 0, maxHours = 0;
    int economy = 5, sedan = 4, luxury = 2;
    int economyHours = 0, sedanHours = 0, luxuryHours = 0;
    float rate, discount, tax, cost;
    float totalRevenue = 0, economyRevenue = 0;
    float sedanRevenue = 0, luxuryRevenue = 0;

    rentals = NULL;

    do {
        printf("\n1. Add rental");
        printf("\n2. Display summary");
        printf("\n0. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);
        getchar();

        if (choice == 1) {
            printf("Enter customer name: ");
            fgets(temp.customerName, 50, stdin);
            temp.customerName[strcspn(temp.customerName, "\n")] = '\0';

            printf("Enter car type E, S or L: ");
            scanf("%c", &temp.carType);
            getchar();

            if (temp.carType >= 'a' && temp.carType <= 'z')
                temp.carType = temp.carType - 32;

            if (temp.carType == 'E' && economy == 0) {
                printf("Economy cars not available\n");
            }
            else if (temp.carType == 'S' && sedan == 0) {
                printf("Sedan cars not available\n");
            }
            else if (temp.carType == 'L' && luxury == 0) {
                printf("Luxury cars not available\n");
            }
            else if (temp.carType != 'E' &&
                     temp.carType != 'S' &&
                     temp.carType != 'L') {
                printf("Invalid car type\n");
            }
            else {
                printf("Enter duration: ");
                scanf("%d", &temp.duration);
                getchar();

                printf("Enter unit H for hours or D for days: ");
                scanf("%c", &temp.unit);
                getchar();

                if (temp.unit >= 'a' && temp.unit <= 'z')
                    temp.unit = temp.unit - 32;

                if (temp.duration <= 0 ||
                    (temp.unit != 'H' && temp.unit != 'D')) {
                    printf("Invalid duration or unit\n");
                }
                else {
                    hours = temp.duration;

                    if (temp.unit == 'D')
                        hours = temp.duration * 24;

                    if (temp.carType == 'E') {
                        if (temp.unit == 'H')
                            rate = 500;
                        else
                            rate = 8000;
                    }
                    else if (temp.carType == 'S') {
                        if (temp.unit == 'H')
                            rate = 700;
                        else
                            rate = 11000;
                    }
                    else {
                        if (temp.unit == 'H')
                            rate = 1000;
                        else
                            rate = 16000;
                    }

                    cost = temp.duration * rate;
                    discount = 0;

                    if (temp.unit == 'D' && temp.duration > 7)
                        discount = cost * 0.10;
                    else if (temp.unit == 'D' && temp.duration > 3)
                        discount = cost * 0.05;

                    cost = cost - discount;
                    tax = cost * 0.16;
                    temp.totalCost = cost + tax;

                    rentals = realloc(rentals, (n + 1) * sizeof(Rental));
                    rentals[n] = temp;
                    n++;

                    if (temp.carType == 'E')
                        economy--;
                    else if (temp.carType == 'S')
                        sedan--;
                    else
                        luxury--;

                    printf("\nInvoice");
                    printf("\nCustomer: %s", temp.customerName);
                    printf("\nDuration: %d %c", temp.duration, temp.unit);
                    printf("\nRate: %f", rate);
                    printf("\nDiscount: %f", discount);
                    printf("\nTax: %f", tax);
                    printf("\nTotal: %f\n", temp.totalCost);
                }
            }
        }

        else if (choice == 2) {
            totalHours = 0;
            maxHours = 0;
            totalRevenue = 0;
            economyRevenue = 0;
            sedanRevenue = 0;
            luxuryRevenue = 0;

            for (i = 0; i < n; i++) {
                p = &rentals[i];

                hours = p->duration;

                if (p->unit == 'D')
                    hours = p->duration * 24;

                totalHours += hours;
                totalRevenue += p->totalCost;

                if (hours > maxHours)
                    maxHours = hours;

                if (p->carType == 'E')
                    economyRevenue += p->totalCost;
                else if (p->carType == 'S')
                    sedanRevenue += p->totalCost;
                else
                    luxuryRevenue += p->totalCost;
            }

            printf("\nTotal rental hours: %d", totalHours);
            printf("\nTotal revenue: %f", totalRevenue);

            if (n > 0)
                printf("\nAverage rental hours: %f",
                       (float)totalHours / n);

            printf("\nEconomy revenue: %f", economyRevenue);
            printf("\nSedan revenue: %f", sedanRevenue);
            printf("\nLuxury revenue: %f", luxuryRevenue);

            for (i = 0; i < n; i++) {
                p = &rentals[i];

                hours = p->duration;

                if (p->unit == 'D')
                    hours = p->duration * 24;

                if (hours == maxHours) {
                    printf("\nLongest rental customer: %s",
                           p->customerName);
                    break;
                }
            }
        }

    } while (choice != 0);

    free(rentals);

    return 0;
}
