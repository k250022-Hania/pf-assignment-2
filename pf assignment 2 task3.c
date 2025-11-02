#include <stdio.h>

#define ROWS 3
#define COLS 3

#define POWER_ON       1   
#define OVERLOAD       2   
#define MAINTENANCE    4   

void updateSector(int grid[ROWS][COLS]) {
    int row, col, choice, flag;
    printf("Enter sector position (row and column): ");
    scanf("%d %d", &row, &col);

    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        printf("Invalid sector coordinates!\n");
        return;
    }

    printf("\nSelect status to modify:\n");
    printf("1. Power (ON/OFF)\n");
    printf("2. Overload (Enable/Disable)\n");
    printf("3. Maintenance (Enable/Disable)\n");
    printf("Your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1: flag = POWER_ON; break;
        case 2: flag = OVERLOAD; break;
        case 3: flag = MAINTENANCE; break;
        default:
            printf("Invalid option selected!\n");
            return;
    }

    int action;
    printf("1. Activate (Turn ON)\n2. Deactivate (Turn OFF)\nSelect action: ");
    scanf("%d", &action);

    if (action == 1)
        grid[row][col] |= flag;  
    else if (action == 2)
        grid[row][col] &= ~flag; 
    else {
        printf("Invalid action entered!\n");
        return;
    }

    printf("Sector (%d, %d) updated successfully!\n", row, col);
}

void querySector(int grid[ROWS][COLS]) {
    int row, col;
    printf("Enter sector position (row and column): ");
    scanf("%d %d", &row, &col);

    if (row < 0 || row >= ROWS || col < 0 || col >= COLS) {
        printf("Invalid coordinates entered!\n");
        return;
    }

    int status = grid[row][col];
    printf("\n--- Sector (%d, %d) Current Status ---\n", row, col);
    printf("Power Supply: %s\n", (status & POWER_ON) ? "ON" : "OFF");
    printf("Overload Condition: %s\n", (status & OVERLOAD) ? "Active" : "Normal");
    printf("Maintenance Mode: %s\n", (status & MAINTENANCE) ? "Enabled" : "Disabled");
    printf("--------------------------------------\n");
}

void runDiagnostic(int grid[ROWS][COLS]) {
    int r, c, overloadCount = 0, maintenanceCount = 0;

    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            if (grid[r][c] & OVERLOAD)
                overloadCount++;
            if (grid[r][c] & MAINTENANCE)
                maintenanceCount++;
        }
    }

    printf("\n===== Power Grid Diagnostic Summary =====\n");
    printf("Total Sectors: %d\n", ROWS * COLS);
    printf("Sectors Under Overload: %d\n", overloadCount);
    printf("Sectors Needing Maintenance: %d\n", maintenanceCount);
    printf("=========================================\n");
}

void displayGrid(int grid[ROWS][COLS]) {
    int r, c;
    printf("\nGrid Overview (bit representation):\n");
    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++) {
            printf("%d\t", grid[r][c]);
        }
        printf("\n");
    }
}

int main() {
    int grid[ROWS][COLS] = {0}; 
    int choice;

    printf("===== IESCO Power Grid Monitoring Console =====\n");

    do {
        printf("\n---------------------- MAIN MENU ----------------------\n");
        printf("1. Modify Sector Status\n");
        printf("2. View Sector Details\n");
        printf("3. Perform System Diagnostic\n");
        printf("4. Show Complete Grid Data\n");
        printf("0. Exit Program\n");
        printf("-------------------------------------------------------\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                updateSector(grid);
                break;
            case 2:
                querySector(grid);
                break;
            case 3:
                runDiagnostic(grid);
                break;
            case 4:
                displayGrid(grid);
                break;
            case 0:
                printf("Shutting down system... Goodbye!\n");
                break;
            default:
                printf("Invalid input! Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}

