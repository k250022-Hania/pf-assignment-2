#include <stdio.h>
#include <string.h>

#define MAX 100

void getCustomerInfo(char name[], char cnic[]) {
    printf("Please enter the customer's name: ");
    getchar();
    gets(name);
    printf("Enter customer's CNIC number: ");
    gets(cnic);
    printf("Customer information saved successfully!\n");
}

void displayInventory(char products[][50], float prices[], int stock[], int count) {
    int i;
    printf("\n---------- Current Inventory ----------\n");
    printf("No.\tProduct\t\tPrice\tAvailable\n");
    printf("---------------------------------------\n");
    for (i = 0; i < count; i++) {
        printf("%d\t%-10s\t%.2f\t%d\n", i + 1, products[i], prices[i], stock[i]);
    }
}

void addToCart(char products[][50], float prices[], int stock[], int count,
               int cartQty[], float *total) {
    int choice, qty;

    displayInventory(products, prices, stock, count);
    printf("\nSelect a product number to add to your cart (0 to stop): ");
    scanf("%d", &choice);

    while (choice != 0) {
        if (choice < 1 || choice > count) {
            printf("Invalid selection! Please try again.\n");
        } else {
            printf("Enter quantity to add: ");
            scanf("%d", &qty);
            if (qty > stock[choice - 1]) {
                printf("Insufficient stock available!\n");
            } else if (qty <= 0) {
                printf("Invalid quantity entered!\n");
            } else {
                cartQty[choice - 1] += qty;
                stock[choice - 1] -= qty;
                *total += prices[choice - 1] * qty;
                printf("%d unit(s) of %s added to your cart.\n", qty, products[choice - 1]);
            }
        }
        printf("\nEnter another product number (0 to finish): ");
        scanf("%d", &choice);
    }
}

void showInvoice(char name[], char cnic[], float total, float discountApplied) {
    printf("\n========== CUSTOMER BILL ==========\n");
    printf("Name: %s\n", name);
    printf("CNIC: %s\n", cnic);
    printf("-----------------------------------\n");
    printf("Discount Applied: %.2f PKR\n", discountApplied);
    printf("Total Payable:    %.2f PKR\n", total);
    printf("===================================\n");
    printf("We appreciate your purchase!\n");
}

int main() {
    char name[50], cnic[20];
    char products[MAX][50] = {"Milk", "Bread", "Sugar", "Rice", "Tea"};
    float prices[MAX] = {180, 120, 150, 250, 500};
    int stock[MAX] = {20, 15, 10, 12, 8};
    int cartQty[MAX] = {0};

    int count = 5;
    int choice;
    float totalBill = 0.0, discountApplied = 0.0;

    printf("===== Supermarket Management Console =====\n");

    do {
        printf("\n-------------------- MAIN MENU --------------------\n");
        printf("1. Input Customer Details\n");
        printf("2. View Product Inventory\n");
        printf("3. Add Products to Cart\n");
        printf("4. Calculate Total Bill\n");
        printf("5. Print Invoice\n");
        printf("0. Exit Program\n");
        printf("--------------------------------------------------\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                getCustomerInfo(name, cnic);
                break;
            case 2:
                displayInventory(products, prices, stock, count);
                break;
            case 3:
                addToCart(products, prices, stock, count, cartQty, &totalBill);
                break;
            case 4: {
                printf("\nYour current bill (before discount): %.2f PKR\n", totalBill);
                printf("Do you have a promo code? (Y/N): ");
                char ch;
                scanf(" %c", &ch);
                if (ch == 'Y' || ch == 'y') {
                    char code[20];
                    printf("Enter promo code: ");
                    scanf("%s", code);
                    if (strcmp(code, "Eid2025") == 0) {
                        discountApplied = totalBill * 0.25;
                        totalBill -= discountApplied;
                        printf("Promo code applied! You saved %.2f PKR (25%% off)\n", discountApplied);
                    } else {
                        printf("Promo code not recognized.\n");
                    }
                } else {
                    printf("No promo code entered.\n");
                }
                break;
            }
            case 5:
                showInvoice(name, cnic, totalBill, discountApplied);
                break;
            case 0:
                printf("Closing program... Goodbye!\n");
                break;
            default:
                printf("Invalid menu choice. Please try again.\n");
        }

    } while (choice != 0);

    return 0;
}

