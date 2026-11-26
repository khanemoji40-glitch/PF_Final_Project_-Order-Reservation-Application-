#include "common.h"
#include <ctype.h>

#define MAX_ORDERS 500

static void trimNewline(char s[])
{
    int len = strlen(s);
    if (len > 0 && s[len - 1] == '\n')
        s[len - 1] = '\0';
}

static int timeToMins(char t[])
{
    int h, m;

    if (strlen(t) != 5 || t[2] != ':')
        return -1;
    if (!isdigit((unsigned char)t[0]) || !isdigit((unsigned char)t[1]) ||
        !isdigit((unsigned char)t[3]) || !isdigit((unsigned char)t[4]))
        return -1;
    h = (t[0] - '0') * 10 + (t[1] - '0');
    m = (t[3] - '0') * 10 + (t[4] - '0');
    if (h > 23 || m > 59)
        return -1;
    return h * 60 + m;
}

static int parseOrderLine(char line[], Order *o)
{
    return sscanf(line, "%d|%14[^|]|%d|%d|%d|%d", &o->orderId, o->phone,
                  &o->itemId, &o->qty, &o->arrivalMins, &o->status) == 6;
}

static int loadAllOrders(Order orders[])
{
    FILE *fp = fopen(ORDER_FILE, "r");
    char line[200];
    Order o;
    int n = 0;

    if (fp == NULL)
        return 0;
    while (n < MAX_ORDERS && fgets(line, sizeof(line), fp) != NULL)
        if (parseOrderLine(line, &o))
            orders[n++] = o;
    fclose(fp);
    return n;
}

static void writeOrder(FILE *fp, Order o)
{
    fprintf(fp, "%d|%s|%d|%d|%d|%d\n", o.orderId, o.phone, o.itemId,
            o.qty, o.arrivalMins, o.status);
}

static int saveAllOrders(Order orders[], int n)
{
    FILE *fp = fopen(ORDER_FILE, "w");
    int i;

    if (fp == NULL)
        return 0;
    for (i = 0; i < n; i++)
        writeOrder(fp, orders[i]);
    fclose(fp);
    return 1;
}

static int nextOrderId()
{
    Order orders[MAX_ORDERS];
    int n = loadAllOrders(orders);
    int i, max = 0;

    for (i = 0; i < n; i++)
        if (orders[i].orderId > max)
            max = orders[i].orderId;
    return max + 1;
}

static void printOrder(Order o)
{
    FoodItem item = getFoodItem(o.itemId);

    printf("\nOrder %d | %02d:%02d\n", o.orderId,
           o.arrivalMins / 60, o.arrivalMins % 60);
    printf("%s x %d\n",
           (item.id == o.itemId) ? item.name : "Unknown item", o.qty);
}

void reserveOrder(char phone[])
{
    Order o;
    FoodItem item;
    char buffer[100];
    FILE *fp;

    displayMenu();

    printf("Item ID: ");
    fgets(buffer, sizeof(buffer), stdin);
    o.itemId = atoi(buffer);
    item = getFoodItem(o.itemId);
    if (item.id == -1 || !item.available)
    {
        suggestAlternative(o.itemId);
        return;
    }

    printf("Quantity: ");
    fgets(buffer, sizeof(buffer), stdin);
    o.qty = atoi(buffer);
    if (o.qty < 1 || o.qty > 50)
    {
        printf("Invalid quantity.\n");
        return;
    }

    printf("Arrival time (HH:MM, 24-hour): ");
    fgets(buffer, sizeof(buffer), stdin);
    trimNewline(buffer);
    o.arrivalMins = timeToMins(buffer);
    if (o.arrivalMins < 0)
    {
        printf("Invalid time.\n");
        return;
    }

    o.orderId = nextOrderId();
    strcpy(o.phone, phone);
    o.status = 1;

    fp = fopen(ORDER_FILE, "a");
    if (fp == NULL)
    {
        printf("File error.\n");
        return;
    }
    writeOrder(fp, o);
    fclose(fp);
    printf("Order reserved. Order ID: %d\n", o.orderId);
}

void viewMyOrders(char phone[])
{
    Order orders[MAX_ORDERS];
    int n = loadAllOrders(orders);
    int i, found = 0;

    for (i = 0; i < n; i++)
        if (orders[i].status == 1 && strcmp(orders[i].phone, phone) == 0)
        {
            printOrder(orders[i]);
            found = 1;
        }
    if (!found)
        printf("No orders.\n");
}

void updateOrder(char phone[])
{
    Order orders[MAX_ORDERS];
    int n = loadAllOrders(orders);
    char buffer[100];
    int id, i, qty, mins;

    viewMyOrders(phone);

    printf("\nOrder ID to update: ");
    fgets(buffer, sizeof(buffer), stdin);
    id = atoi(buffer);

    for (i = 0; i < n; i++)
        if (orders[i].orderId == id && orders[i].status == 1 &&
            strcmp(orders[i].phone, phone) == 0)
        {
            printf("New quantity (Enter to keep): ");
            fgets(buffer, sizeof(buffer), stdin);
            trimNewline(buffer);
            if (strlen(buffer) > 0)
            {
                qty = atoi(buffer);
                if (qty < 1 || qty > 50)
                {
                    printf("Invalid quantity.\n");
                    return;
                }
                orders[i].qty = qty;
            }

            printf("New arrival time (HH:MM, Enter to keep): ");
            fgets(buffer, sizeof(buffer), stdin);
            trimNewline(buffer);
            if (strlen(buffer) > 0)
            {
                mins = timeToMins(buffer);
                if (mins < 0)
                {
                    printf("Invalid time.\n");
                    return;
                }
                orders[i].arrivalMins = mins;
            }

            if (saveAllOrders(orders, n))
                printf("Order updated.\n");
            else
                printf("File error.\n");
            return;
        }
    printf("Order not found.\n");
}

void cancelOrder(char phone[])
{
    Order orders[MAX_ORDERS];
    int n = loadAllOrders(orders);
    char buffer[20];
    int id, i;

    viewMyOrders(phone);

    printf("\nOrder ID to cancel: ");
    fgets(buffer, sizeof(buffer), stdin);
    id = atoi(buffer);

    for (i = 0; i < n; i++)
        if (orders[i].orderId == id && orders[i].status == 1 &&
            strcmp(orders[i].phone, phone) == 0)
        {
            orders[i].status = 0;
            if (saveAllOrders(orders, n))
                printf("Order cancelled.\n");
            else
                printf("File error.\n");
            return;
        }
    printf("Order not found.\n");
}
