#include "common.h"

#define MAX_ORDERS 500

static int parseOrderLine(char line[], Order *o)
{
    return sscanf(line, "%d|%14[^|]|%d|%d|%d|%d", &o->orderId, o->phone,
                  &o->itemId, &o->qty, &o->arrivalMins, &o->status) == 6;
}

static int loadActiveOrders(Order orders[])
{
    FILE *fp = fopen(ORDER_FILE, "r");
    char line[200];
    Order o;
    int n = 0;

    if (fp == NULL)
        return 0;
    while (n < MAX_ORDERS && fgets(line, sizeof(line), fp) != NULL)
        if (parseOrderLine(line, &o) && o.status == 1)
            orders[n++] = o;
    fclose(fp);
    return n;
}

static void getCustomerName(char phone[], char nameOut[])
{
    FILE *fp = fopen(CUSTOMER_FILE, "r");
    char line[120], ph[15], nm[50];
    int id;

    strcpy(nameOut, "Unknown");
    if (fp == NULL)
        return;
    while (fgets(line, sizeof(line), fp) != NULL)
        if (sscanf(line, "%d|%14[^|]|%49[^\n]", &id, ph, nm) == 3 &&
            strcmp(ph, phone) == 0)
        {
            strcpy(nameOut, nm);
            break;
        }
    fclose(fp);
}

static void sortByArrival(Order orders[], int n)
{
    int i, j;
    Order temp;

    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - i - 1; j++)
            if (orders[j].arrivalMins > orders[j + 1].arrivalMins)
            {
                temp = orders[j];
                orders[j] = orders[j + 1];
                orders[j + 1] = temp;
            }
}

void viewAllOrders()
{
    Order orders[MAX_ORDERS];
    char custName[50];
    FoodItem item;
    int n, i;

    n = loadActiveOrders(orders);
    if (n == 0)
    {
        printf("No orders.\n");
        return;
    }
    sortByArrival(orders, n);

    for (i = 0; i < n; i++)
    {
        getCustomerName(orders[i].phone, custName);
        item = getFoodItem(orders[i].itemId);
        printf("\nOrder %d | %02d:%02d | %s (%s)\n", orders[i].orderId,
               orders[i].arrivalMins / 60, orders[i].arrivalMins % 60,
               custName, orders[i].phone);
        printf("%s x %d\n",
               (item.id == orders[i].itemId) ? item.name : "Unknown item",
               orders[i].qty);
    }
}
