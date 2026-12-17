#include <stdio.h>
#include <string.h>

#define LOW_STOCK 5    /* quantity below this = low stock  */

char itemnames[50][30];
char categories[50][30];
int quantities[50];
float prices[50];
int itemCount = 0;   /* how many items are in the stock */


// print one row of the stock table
void printitem(int i)
{
    printf("%-5d %-20s %-15s %-8d %10.2f\n",
           i + 1, itemnames[i], categories[i], quantities[i], prices[i]);
}

void printheader(void)
{
    printf("Item number \t Item Name\tCategory\tQuantity\tPrice\n");
    printf("---------------------------------------------------------------\n");
}

/* viewitems: display all items in stock */
void viewitems(void)
{
    int i;
    if (itemCount == 0) {
        printf("No items in stock.\n");
        return;
    }
    printheader();
    for (i = 0; i < itemCount; i++) {
        printitem(i);
    }
    
}

void additem(void)
{
    if (itemCount >= 50) {
        printf("Stock is full. Cannot add more items.\n");
        return;
    }
    printf("Enter item name: ");
    scanf("%s", itemnames[itemCount]);
    printf("Enter category: ");
    scanf("%s", categories[itemCount]);
    printf("Enter quantity: ");
    scanf("%d", &quantities[itemCount]);
    printf("Enter price: ");
    scanf("%f", &prices[itemCount]);
    
    itemCount++;
    printf("Item added successfully.\n");
}

void updateitem(void)
{
    int itemNumber;
    printf("Enter item number to update: ");
    scanf("%d", &itemNumber);
    if (itemNumber < 1 || itemNumber > itemCount) {
        printf("Invalid item number.\n");
        return;
    }
    int index = itemNumber - 1;
    printf("Enter new quantity: ");
    scanf("%d", &quantities[index]);
    printf("Enter new price: ");
    scanf("%f", &prices[index]);
    
    printf("Item updated successfully.\n");
}

void viewlowstock(void)
{
    int i;
    int found = 0;
    printheader();
    for (i = 0; i < itemCount; i++) {
        if (quantities[i] < LOW_STOCK) {
            printitem(i);
            found = 1;
        }
    }
    if (!found) {
        printf("No low stock items.\n");
    }
}

void viewsummary(void)
{
    int i;
    float itemvalue, totalValue = 0.0;

    if (itemCount == 0) {
        printf("No items in stock.\n");
        return;
    }
    printf("%-5s %-20s %12s\n", "Item", "Name", "Value");
    printf("---------------------------------------------------------------\n");
    for (i = 0; i < itemCount; i++) {
        itemvalue = quantities[i] * prices[i];
        printf("%-5d %-20s %10.2f\n", i + 1, itemnames[i], itemvalue);
        totalValue += itemvalue;
    }
    printf("---------------------------------------------------------------\n");
    printf("Total value of stock: %.2f\n", totalValue);
}

void showmenu(void)
{
    printf("\nStock Management System\n");
    printf("1. View all items\n");
    printf("2. Add new item\n");
    printf("3. Update item\n");
    printf("4. View low stock items\n");
    printf("5. View stock summary\n");
    printf("6. Exit\n");
    printf("Enter your choice: ");
}

int main() {
    int choice;
    while (choice != 6) {
        showmenu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                viewitems();
                break;
            case 2:
                additem();
                break;
            case 3:
                updateitem();
                break;
            case 4:
                viewlowstock();
                break;
            case 5:
                viewsummary();
                break;
            case 6:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;   
}