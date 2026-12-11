#include <stdio.h>
#include <string.h>

#define MAX_RECORDS 50

// Function declarations
void addVehicle(char vehicle_nos[][20], int entry_hours[], int *count);
void exitVehicle(char vehicle_nos[][20], int entry_hours[], int *count);
void viewVehicles(char vehicle_nos[][20], int entry_hours[], int count);

int main() {
    char vehicle_nos[MAX_RECORDS][20];
    int entry_hours[MAX_RECORDS];
    int count = 0; // Tracks total vehicles currently in the system
    int choice;

    do {
        printf("\n=== PARKING LOT LOG MENU ===\n");
        printf("1. Vehicle Entry\n");
        printf("2. Vehicle Exit\n");
        printf("3. View All Parked Vehicles\n");
        printf("4. Exit\n");
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);

        switch(choice) {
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
    } while(choice != 4);

    return 0;
}

// Function 1: Vehicle Entry
void addVehicle(char vehicle_nos[][20], int entry_hours[], int *count) {
    if (*count >= MAX_RECORDS) {
        printf("\n[Error] Parking lot is full! (Max 50 records)\n");
    } else {
        printf("\nEnter vehicle number: ");
        scanf("%s", vehicle_nos[*count]);
        printf("Enter entry hour (0-23): ");
        scanf("%d", &entry_hours[*count]);
        
        (*count)++;
        printf("\n[Success] Vehicle added successfully! Assigned S.No.: %d\n", *count);
    }
}

// Function 2: Vehicle Exit
void exitVehicle(char vehicle_nos[][20], int entry_hours[], int *count) {
    if (*count == 0) {
        printf("\n[Error] No vehicles currently parked in the lot.\n");
    } else {
        char target_vehicle[20];
        int found = 0;
        
        printf("\nEnter vehicle number to exit (remove): ");
        scanf("%s", target_vehicle);

        for (int i = 0; i < *count; i++) {
            if (strcmp(vehicle_nos[i], target_vehicle) == 0) {
                for (int j = i; j < *count - 1; j++) {
                    strcpy(vehicle_nos[j], vehicle_nos[j + 1]);
                    entry_hours[j] = entry_hours[j + 1];
                }
                (*count)--;
                found = 1;
                printf("\n[Success] Vehicle %s has exited the parking lot.\n", target_vehicle);
                break;
            }
        }
        if (!found) {
            printf("\n[Error] Vehicle number '%s' not found.\n", target_vehicle);
        }
    }
}

// Function 3: View All Parked Vehicles
void viewVehicles(char vehicle_nos[][20], int entry_hours[], int count) {
    if (count == 0) {
        printf("\n[Info] No vehicles are currently parked.\n");
    } else {
        printf("\n--- CURRENT PARKED VEHICLES ---\n");
        printf("%-10s %-20s %-15s\n", "S.No.", "Vehicle Number", "Entry Hour");
        printf("----------------------------------------\n");
        for (int i = 0; i < count; i++) {
            printf("%-10d %-20s %-15d\n", i + 1, vehicle_nos[i], entry_hours[i]);
        }
        printf("----------------------------------------\n");
    }
}
