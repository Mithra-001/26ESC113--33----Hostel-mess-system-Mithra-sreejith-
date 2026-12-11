
#include <stdio.h>
#include <string.h>

#define MAX_RESIDENTS 100
#define NAME_LENGTH 100
#define ROOM_LENGTH 20
#define FIXED_CHARGE 500.0
#define MEAL_RATE 100.0

typedef struct {
    char name[NAME_LENGTH];
    char roomNumber[ROOM_LENGTH];
    int mealsTaken;
    double bill;
} Resident;

Resident residents[MAX_RESIDENTS];
int residentCount = 0;

/* Clear input buffer */
void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

/* F1: Add Resident */
void addResident(void) {

    if (residentCount >= MAX_RESIDENTS) {
        printf("Resident list is full.\n");
        return;
    }

    Resident resident;

    printf("Resident name: ");
    if (fgets(resident.name, sizeof(resident.name), stdin) == NULL)
        return;

    resident.name[strcspn(resident.name, "\n")] = '\0';

    printf("Room number: ");
    if (fgets(resident.roomNumber,
              sizeof(resident.roomNumber), stdin) == NULL)
        return;

    resident.roomNumber[strcspn(resident.roomNumber, "\n")] = '\0';

    printf("Meals taken: ");

    if (scanf("%d", &resident.mealsTaken) != 1) {
        printf("Invalid meal count.\n");
        clearInputBuffer();
        return;
    }

    clearInputBuffer();

    if (resident.mealsTaken < 0) {
        printf("Meals cannot be negative.\n");
        return;
    }

    resident.bill = 0.0;

    residents[residentCount] = resident;
    residentCount++;

    printf("Resident added successfully.\n");
}

/* F2: Calculate Bills */
void calculateBills(void) {

    int i;

    if (residentCount == 0) {
        printf("No residents available.\n");
        return;
    }

    for (i = 0; i < residentCount; i++) {

        residents[i].bill =
            FIXED_CHARGE +
            (residents[i].mealsTaken * MEAL_RATE);
    }

    printf("\nAll resident bills calculated successfully!\n");
}

/* F3: View Residents with Bills and Total Collection */
void viewResidents(void) {

    int i;
    double totalCollection = 0.0;

    if (residentCount == 0) {
        printf("No residents have been added yet.\n");
        return;
    }

    printf("\n--------------- HOSTEL MESS BILL ---------------\n");

    printf("%-8s %-20s %-12s %-10s %-12s\n",
           "S.No.", "Name", "Room No.", "Meals", "Bill");

    printf("---------------------------------------------------------------\n");

    for (i = 0; i < residentCount; i++) {

        printf("%-8d %-20s %-12s %-10d Rs.%-9.2f\n",
               i + 1,
               residents[i].name,
               residents[i].roomNumber,
               residents[i].mealsTaken,
               residents[i].bill);

        totalCollection += residents[i].bill;
    }

    printf("---------------------------------------------------------------\n");

    printf("Total Collection: Rs. %.2f\n", totalCollection);

    printf("\nFixed Charge: Rs. %.2f\n", FIXED_CHARGE);
    printf("Per Meal Charge: Rs. %.2f\n", MEAL_RATE);
}

/* Main Function */
int main(void) {

    int choice;

    while (1) {

        printf("\n===== HOSTEL MESS BILL SYSTEM =====\n");
        printf("1. Add Resident\n");
        printf("2. Calculate Bills\n");
        printf("3. View All Residents with Bills\n");
        printf("4. Exit\n");

        printf("Choose an option: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            clearInputBuffer();
            continue;
        }

        clearInputBuffer();

        switch (choice) {

            case 1:
                addResident();
                break;

            case 2:
                calculateBills();
                break;

            case 3:
                viewResidents();
                break;

            case 4:
                printf("Goodbye!\n");
                return 0;

            default:
                printf("Invalid option. Try again.\n");
        }
    }

    return 0;
}

