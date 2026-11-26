#include "common.h"

#define STAFF_PASSWORD "admin123"

void updateOrder(char phone[]);

int readChoice() {
    char line[20];
    int choice;

    if (fgets(line, sizeof(line), stdin) == NULL) {
        return -1;
    }
    if (sscanf(line, "%d", &choice) != 1) {
        return -1;
    }
    return choice;
}

void customerMenu(char phone[]) {
    int choice;

    do {
        printf("\n------ CUSTOMER MENU ------\n");
        printf("1. View menu\n");
        printf("2. Reserve a new order\n");
        printf("3. View my orders\n");
        printf("4. Update an order\n");
        printf("5. Cancel an order\n");
        printf("6. Logout\n");
        printf("Enter choice: ");
        choice = readChoice();

        switch (choice) {
            case 1:
                displayMenu();
                break;
            case 2:
                reserveOrder(phone);
                break;
            case 3:
                viewMyOrders(phone);
                break;
            case 4:
                updateOrder(phone);
                break;
            case 5:
                cancelOrder(phone);
                break;
            case 6:
                printf("Logged out.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
}

void customerSection() {
    int choice;
    char phone[15];

    do {
        printf("\n------ CUSTOMER ------\n");
        printf("1. Register\n");
        printf("2. Login\n");
        printf("3. Back\n");
        printf("Enter choice: ");
        choice = readChoice();

        switch (choice) {
            case 1:
                registerCustomer();
                break;
            case 2:
                if (loginCustomer(phone)) {
                    customerMenu(phone);
                } else {
                    printf("Login failed.\n");
                }
                break;
            case 3:
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 3);
}

int staffLogin() {
    char password[30];
    int attempts;

    for (attempts = 0; attempts < 3; attempts++) {
        printf("Enter staff password: ");
        if (fgets(password, sizeof(password), stdin) == NULL) {
            return 0;
        }
        password[strcspn(password, "\n")] = '\0';

        if (strcmp(password, STAFF_PASSWORD) == 0) {
            return 1;
        }
        printf("Wrong password.\n");
    }
    return 0;
}

void staffSection() {
    int choice;

    if (!staffLogin()) {
        printf("Access denied.\n");
        return;
    }

    do {
        printf("\n------ STAFF MENU ------\n");
        printf("1. View upcoming reserved orders\n");
        printf("2. View menu\n");
        printf("3. Back\n");
        printf("Enter choice: ");
        choice = readChoice();

        switch (choice) {
            case 1:
                viewAllOrders();
                break;
            case 2:
                displayMenu();
                break;
            case 3:
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 3);
}

int main() {
    int choice;

    do {
        printf("\n===== ORDER RESERVATION SYSTEM =====\n");
        printf("1. Customer\n");
        printf("2. Restaurant staff\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        choice = readChoice();

        switch (choice) {
            case 1:
                customerSection();
                break;
            case 2:
                staffSection();
                break;
            case 3:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 3);

    return 0;
}
