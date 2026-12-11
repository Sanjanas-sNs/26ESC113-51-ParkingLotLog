#include <stdio.h>
#include <string.h>

#define MAX_RECORDS 50
#define RATE_PER_HOUR 20

/* Function declarations */
void addVehicle(char vehicle_nos[][20], int entry_hours[], int *count);
void exitVehicle(char vehicle_nos[][20], int entry_hours[], int *count);
void viewVehicles(char vehicle_nos[][20], int entry_hours[], int count);

int main() {
    char vehicle_nos[MAX_RECORDS][20];
    int entry_hours[MAX_RECORDS];
    int count = 0;
    int choice;

    do {
        printf("\n=== PARKING LOT LOG MENU ===\n");
        printf("1. Vehicle Entry\n");
        printf("2. Vehicle Exit\n");
        printf("3. View All Parked Vehicles\n");
        printf("4. Exit\n");
        printf("Enter your choice (1-4): ");
        
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n'); /* Clear invalid input */
            choice = 0;
        }

        switch (choice) {
            case 1:
                addVehicle(vehicle_nos, entry_hours, &count);
                break;
            case 2:
                exitVehicle(vehicle_nos, entry_hours, &count);
                break;
            case 3:
                viewVehicles(vehicle_nos, entry_hours, count);
                break;
            case 4:
                printf("\nExiting program. Goodbye!\n");
                break;
            default:
                printf("\n[Error] Invalid choice! Please choose between 1 and 4.\n");
        }
    } while (choice != 4);

    return 0;
}

/* Function 1: Vehicle Entry (Rejects duplicates) */
void addVehicle(char vehicle_nos[][20], int entry_hours[], int *count) {
    char new_vehicle[20];
    int i;

    if (*count >= MAX_RECORDS) {
        printf("\n[Error] Parking lot is full! (Max 50 records)\n");
        return;
    }

    printf("\nEnter vehicle number: ");
    scanf("%19s", new_vehicle);

    /* Check if vehicle is already parked */
    for (i = 0; i < *count; i++) {
        if (strcmp(vehicle_nos[i], new_vehicle) == 0) {
            printf("\n[Error] Vehicle '%s' is already parked in the lot!\n", new_vehicle);
            return;
        }
    }

    strcpy(vehicle_nos[*count], new_vehicle);

    printf("Enter entry hour (0-23): ");
    scanf("%d", &entry_hours[*count]);

    if (entry_hours[*count] < 0 || entry_hours[*count] > 23) {
        printf("\n[Error] Invalid entry hour! Must be between 0 and 23.\n");
        return;
    }

    (*count)++;
    printf("\n[Success] Vehicle added successfully! Assigned S.No.: %d\n", *count);
}

/* Function 2: Vehicle Exit (Calculates $20/hour & displays entry/exit hours) */
void exitVehicle(char vehicle_nos[][20], int entry_hours[], int *count) {
    char target_vehicle[20];
    int exit_hour, duration, charge;
    int found = 0;
    int i, j;

    if (*count == 0) {
        printf("\n[Error] No vehicles currently parked in the lot.\n");
        return;
    }

    printf("\nEnter vehicle number to exit: ");
    scanf("%19s", target_vehicle);

    for (i = 0; i < *count; i++) {
        if (strcmp(vehicle_nos[i], target_vehicle) == 0) {
            found = 1;

            printf("Enter exit hour (0-23): ");
            scanf("%d", &exit_hour);

            if (exit_hour < entry_hours[i] || exit_hour > 23) {
                printf("\n[Error] Invalid exit hour! Must be between %d and 23.\n", entry_hours[i]);
                return;
            }

            duration = exit_hour - entry_hours[i];
            if (duration == 0) {
                duration = 1; /* Minimum 1 hour charge */
            }
            charge = duration * RATE_PER_HOUR;

            printf("\n--- PARKING RECEIPT ---\n");
            printf("Vehicle Number : %s\n", vehicle_nos[i]);
            printf("Entry Hour     : %d\n", entry_hours[i]);
            printf("Exit Hour      : %d\n", exit_hour);
            printf("Total Hours    : %d\n", duration);
            printf("Parking Charge : $%d\n", charge);
            printf("-----------------------\n");

            /* Remove exited vehicle from active parked list */
            for (j = i; j < *count - 1; j++) {
                strcpy(vehicle_nos[j], vehicle_nos[j + 1]);
                entry_hours[j] = entry_hours[j + 1];
            }
            (*count)--;
            break;
        }
    }

    if (!found) {
        printf("\n[Error] Vehicle number '%s' not found.\n", target_vehicle);
    }
}

/* Function 3: View All Parked Vehicles */
void viewVehicles(char vehicle_nos[][20], int entry_hours[], int count) {
    int i;

    if (count == 0) {
        printf("\n[Info] No vehicles are currently parked.\n");
    } else {
        printf("\n--- CURRENT PARKED VEHICLES ---\n");
        printf("%-10s %-20s %-15s\n", "S.No.", "Vehicle Number", "Entry Hour");
        printf("----------------------------------------------\n");
        for (i = 0; i < count; i++) {
            printf("%-10d %-20s %-15d\n", i + 1, vehicle_nos[i], entry_hours[i]);
        }
        printf("----------------------------------------------\n");
    }
}