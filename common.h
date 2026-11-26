#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// ----- File names -----
#define MENU_FILE      "menu.txt"
#define CUSTOMER_FILE  "customers.txt"
#define ORDER_FILE     "orders.txt"

// ----- Structs -----
typedef struct {
    int id;
    char name[40];
    float price;
    int available;
    int altId;
} FoodItem;

typedef struct {
    int id;
    char name[50];
    char phone[15];
} Customer;

typedef struct {
    int orderId;
    char phone[15];
    int itemId;
    int qty;
    int arrivalMins;
    int status;
} Order;

// ----- Function prototypes -----
// menu.c
void displayMenu();
FoodItem getFoodItem(int id);
void suggestAlternative(int id);

// order.c
void reserveOrder(char phone[]);
void viewMyOrders(char phone[]);
void cancelOrder(char phone[]);

// customer.c / admin.c
void registerCustomer();
int loginCustomer(char phone[]);
void viewAllOrders();

#endif
