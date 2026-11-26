#include "common.h"

void createDefaultMenu() {
    FILE *menuFile = fopen(MENU_FILE, "w");
    if (menuFile == NULL) {
        return;
    }
    fprintf(menuFile, "1,Chicken Burger,350.00,1,2\n");
    fprintf(menuFile, "2,Beef Burger,450.00,1,1\n");
    fprintf(menuFile, "3,Zinger Wrap,300.00,0,1\n");
    fprintf(menuFile, "4,French Fries,150.00,1,0\n");
    fprintf(menuFile, "5,Pasta Alfredo,500.00,1,6\n");
    fprintf(menuFile, "6,Club Sandwich,400.00,1,5\n");
    fprintf(menuFile, "7,Cold Drink,100.00,1,0\n");
    fprintf(menuFile, "8,Chocolate Brownie,250.00,0,0\n");
    fclose(menuFile);
}

FILE *openMenuFile() {
    FILE *menuFile = fopen(MENU_FILE, "r");
    if (menuFile == NULL) {
        createDefaultMenu();
        menuFile = fopen(MENU_FILE, "r");
    }
    return menuFile;
}

int readFoodItem(FILE *menuFile, FoodItem *item) {
    int result = fscanf(menuFile, " %d,%39[^,],%f,%d,%d",
                        &item->id, item->name, &item->price,
                        &item->available, &item->altId);
    return result == 5;
}

void displayMenu() {
    FILE *menuFile = openMenuFile();
    FoodItem item;
    int count = 0;

    if (menuFile == NULL) {
        printf("Error: menu file could not be opened.\n");
        return;
    }

    printf("\n================ MENU ================\n");
    printf("%-4s %-22s %-12s %s\n", "ID", "Item", "Price", "Status");
    printf("--------------------------------------------------------\n");

    while (readFoodItem(menuFile, &item)) {
        printf("%-4d %-22s Rs.%-9.2f %s\n",
               item.id, item.name, item.price,
               item.available ? "Available" : "Not available");
        count++;
    }
    fclose(menuFile);

    if (count == 0) {
        printf("The menu is empty.\n");
    }
    printf("========================================\n");
}

FoodItem getFoodItem(int id) {
    FILE *menuFile = openMenuFile();
    FoodItem item;
    FoodItem notFound;

    notFound.id = -1;
    strcpy(notFound.name, "");
    notFound.price = 0;
    notFound.available = 0;
    notFound.altId = 0;

    if (menuFile == NULL) {
        return notFound;
    }

    while (readFoodItem(menuFile, &item)) {
        if (item.id == id) {
            fclose(menuFile);
            return item;
        }
    }
    fclose(menuFile);
    return notFound;
}

void suggestAlternative(int id) {
    FoodItem item = getFoodItem(id);
    FoodItem alternative;

    if (item.id == -1) {
        printf("Item with ID %d was not found on the menu.\n", id);
        return;
    }

    if (item.available) {
        printf("%s is available.\n", item.name);
        return;
    }

    if (item.altId == 0) {
        printf("Sorry, %s is not available and has no alternative right now.\n", item.name);
        return;
    }

    alternative = getFoodItem(item.altId);

    if (alternative.id == -1 || !alternative.available) {
        printf("Sorry, %s is not available and its alternative is also unavailable.\n", item.name);
        return;
    }

    printf("Sorry, %s is not available.\n", item.name);
    printf("We suggest: %s (Item ID %d, Rs.%.2f)\n", alternative.name, alternative.id, alternative.price);
}
