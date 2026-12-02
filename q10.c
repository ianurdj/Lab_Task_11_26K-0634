#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int quantity;
    int price;
    int expiryMonth;
    int expiryYear;
} Medicine;

int findMedicine(Medicine *m, int n, char name[]) {
    int i;

    for (i = 0; i < n; i++) {
        if (strcmp(m[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

int main() {
    Medicine *m;
    Medicine temp;
    int n = 0;
    int choice, i, j, pos;
    int quantity, bill;
    int month, year;
    int totalValue, highestValue, highestPos;

    m = malloc(sizeof(Medicine));

    printf("Enter current month: ");
    scanf("%d", &month);

    printf("Enter current year: ");
    scanf("%d", &year);

    do {
        printf("\n1. Add medicine");
        printf("\n2. Remove medicine");
        printf("\n3. Sell medicine");
        printf("\n4. Restock medicine");
        printf("\n5. Search medicine");
        printf("\n6. Display inventory");
        printf("\n7. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char name[50];

            printf("Enter medicine name: ");
            getchar();
            fgets(name, 50, stdin);
            name[strcspn(name, "\n")] = '\0';

            pos = findMedicine(m, n, name);

            if (pos != -1) {
                printf("Medicine already exists\n");
            }
            else {
                m = realloc(m, (n + 1) * sizeof(Medicine));

                strcpy(m[n].name, name);

                printf("Enter quantity: ");
                scanf("%d", &m[n].quantity);

                printf("Enter price: ");
                scanf("%d", &m[n].price);

                printf("Enter expiry month: ");
                scanf("%d", &m[n].expiryMonth);

                printf("Enter expiry year: ");
                scanf("%d", &m[n].expiryYear);

                n++;
            }
        }

        else if (choice == 2) {
            char name[50];

            printf("Enter medicine name: ");
            getchar();
            fgets(name, 50, stdin);
            name[strcspn(name, "\n")] = '\0';

            pos = findMedicine(m, n, name);

            if (pos == -1) {
                printf("Medicine not found\n");
            }
            else {
                for (i = pos; i < n - 1; i++) {
                    m[i] = m[i + 1];
                }

                n--;

                m = realloc(m, n * sizeof(Medicine));

                printf("Medicine removed\n");
            }
        }

        else if (choice == 3) {
            char name[50];

            printf("Enter medicine name: ");
            getchar();
            fgets(name, 50, stdin);
            name[strcspn(name, "\n")] = '\0';

            pos = findMedicine(m, n, name);

            if (pos == -1) {
                printf("Medicine not found\n");
            }
            else {
                printf("Enter quantity to sell: ");
                scanf("%d", &quantity);

                if (quantity > m[pos].quantity) {
                    printf("Not enough stock\n");
                }
                else {
                    m[pos].quantity -= quantity;
                    bill = quantity * m[pos].price;

                    printf("Bill: %d\n", bill);
                }
            }
        }

        else if (choice == 4) {
            char name[50];

            printf("Enter medicine name: ");
            getchar();
            fgets(name, 50, stdin);
            name[strcspn(name, "\n")] = '\0';

            pos = findMedicine(m, n, name);

            if (pos == -1) {
                printf("Medicine not found\n");
            }
            else {
                printf("Enter quantity to add: ");
                scanf("%d", &quantity);

                m[pos].quantity += quantity;

                printf("Stock updated\n");
            }
        }

        else if (choice == 5) {
            char name[50];

            printf("Enter medicine name: ");
            getchar();
            fgets(name, 50, stdin);
            name[strcspn(name, "\n")] = '\0';

            pos = findMedicine(m, n, name);

            if (pos == -1) {
                printf("Medicine not found\n");
            }
            else {
                printf("Name: %s\n", m[pos].name);
                printf("Quantity: %d\n", m[pos].quantity);
                printf("Price: %d\n", m[pos].price);
                printf("Expiry: %d / %d\n",
                       m[pos].expiryMonth, m[pos].expiryYear);
            }
        }

        else if (choice == 6) {
            totalValue = 0;
            highestValue = 0;
            highestPos = -1;

            printf("\nMedicine Inventory\n");

            for (i = 0; i < n; i++) {
                printf("Name: %s\n", m[i].name);
                printf("Quantity: %d\n", m[i].quantity);
                printf("Price: %d\n", m[i].price);
                printf("Expiry: %d / %d\n",
                       m[i].expiryMonth, m[i].expiryYear);

                totalValue += m[i].quantity * m[i].price;

                if (m[i].quantity * m[i].price > highestValue) {
                    highestValue = m[i].quantity * m[i].price;
                    highestPos = i;
                }

                if (m[i].quantity < 10) {
                    printf("Low stock\n");
                }

                if (m[i].expiryYear < year ||
                    (m[i].expiryYear == year &&
                     m[i].expiryMonth < month)) {
                    printf("Expired medicine\n");
                }
                else if (m[i].expiryYear == year &&
                         m[i].expiryMonth <= month + 3) {
                    printf("Expiring soon\n");
                }
            }

            printf("Total inventory value: %d\n", totalValue);

            if (highestPos != -1) {
                printf("Highest value medicine: %s\n",
                       m[highestPos].name);
            }
        }

    } while (choice != 7);

    free(m);

    return 0;
}
