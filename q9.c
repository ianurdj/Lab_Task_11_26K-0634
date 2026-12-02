#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int gateNumber;
    int inside;
    int total;
    int capacity;
    int closed;
} Gate;

int main() {
    Gate *gates;
    int n, i, choice, gate, people;
    int totalInside, highest, highestGate;
    int j;
    Gate temp;

    printf("Enter number of gates: ");
    scanf("%d", &n);

    gates = malloc(n * sizeof(Gate));

    for (i = 0; i < n; i++) {
        gates[i].gateNumber = i + 1;
        gates[i].inside = 0;
        gates[i].total = 0;
        gates[i].closed = 0;

        printf("Enter capacity of gate %d: ", i + 1);
        scanf("%d", &gates[i].capacity);
    }

    do {
        printf("\n1. Add new gate");
        printf("\n2. Entry");
        printf("\n3. Exit");
        printf("\n4. Close gate");
        printf("\n5. Display report");
        printf("\n6. Sort gates");
        printf("\n7. Exit");
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            gates = realloc(gates, (n + 1) * sizeof(Gate));

            gates[n].gateNumber = n + 1;
            gates[n].inside = 0;
            gates[n].total = 0;
            gates[n].closed = 0;

            printf("Enter capacity: ");
            scanf("%d", &gates[n].capacity);

            n++;
        }

        else if (choice == 2) {
            printf("Enter gate number: ");
            scanf("%d", &gate);

            if (gate < 1 || gate > n) {
                printf("Invalid gate\n");
            }
            else if (gates[gate - 1].closed == 1) {
                printf("Gate is closed\n");
            }
            else {
                printf("Enter number of people: ");
                scanf("%d", &people);

                if (gates[gate - 1].inside + people >
                    gates[gate - 1].capacity) {
                    printf("Capacity limit reached\n");
                }
                else {
                    gates[gate - 1].inside += people;
                    gates[gate - 1].total += people;

                    if (gates[gate - 1].inside >=
                        gates[gate - 1].capacity * 0.9) {
                        printf("Warning: Gate is almost full\n");
                    }
                }
            }
        }

        else if (choice == 3) {
            printf("Enter gate number: ");
            scanf("%d", &gate);

            if (gate < 1 || gate > n) {
                printf("Invalid gate\n");
            }
            else {
                printf("Enter number of people leaving: ");
                scanf("%d", &people);

                if (people > gates[gate - 1].inside) {
                    printf("Invalid exit\n");
                }
                else {
                    gates[gate - 1].inside -= people;
                }
            }
        }

        else if (choice == 4) {
            printf("Enter gate number: ");
            scanf("%d", &gate);

            if (gate >= 1 && gate <= n) {
                gates[gate - 1].closed = 1;
                printf("Gate closed\n");
            }
            else {
                printf("Invalid gate\n");
            }
        }

        else if (choice == 5) {
            totalInside = 0;
            highest = 0;
            highestGate = 0;

            printf("\nGate Report\n");

            for (i = 0; i < n; i++) {
                printf("Gate %d\n", gates[i].gateNumber);
                printf("People inside: %d\n", gates[i].inside);
                printf("Total entries: %d\n", gates[i].total);

                if (gates[i].closed == 1) {
                    printf("Status: Closed\n");
                }
                else {
                    printf("Status: Open\n");
                }

                totalInside += gates[i].inside;

                if (gates[i].total > highest) {
                    highest = gates[i].total;
                    highestGate = gates[i].gateNumber;
                }
            }

            printf("Total people inside: %d\n", totalInside);
            printf("Highest attendance gate: %d\n", highestGate);

            for (i = 0; i < n; i++) {
                if (totalInside > 0) {
                    printf("Gate %d share: %f\n",
                           gates[i].gateNumber,
                           gates[i].inside * 100.0 / totalInside);
                }
            }
        }

        else if (choice == 6) {
            for (i = 0; i < n - 1; i++) {
                for (j = 0; j < n - i - 1; j++) {
                    if (gates[j].total < gates[j + 1].total) {
                        temp = gates[j];
                        gates[j] = gates[j + 1];
                        gates[j + 1] = temp;
                    }
                }
            }

            printf("Gates sorted by attendance\n");
        }

    } while (choice != 7);

    free(gates);

    return 0;
}
