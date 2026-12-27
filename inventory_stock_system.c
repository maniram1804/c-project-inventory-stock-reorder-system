#include <stdio.h>
#include <string.h>

#define MAX_ITEMS 100

struct InventoryItem {
    int itemId;
    char name[35];
    char category[20];
    int stock;
    int reorderLevel;
    float price;
};

struct InventoryItem items[MAX_ITEMS];
int itemCount = 0;

/* Remove the remaining characters from the input line. */
void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Keep reading until the end of the line. */
    }
}

/* Read an integer safely. */
int readInt(const char prompt[]) {
    int value;

    while (1) {
        printf("%s", prompt);

        if (scanf("%d", &value) == 1) {
            clearInputBuffer();
            return value;
        }

        printf("Invalid input. Please enter a whole number.\n");
        clearInputBuffer();
    }
}

/* Read a price safely. */
float readFloat(const char prompt[]) {
    float value;

    while (1) {
        printf("%s", prompt);

        if (scanf("%f", &value) == 1) {
            clearInputBuffer();
            return value;
        }

        printf("Invalid input. Please enter a number.\n");
        clearInputBuffer();
    }
}

/* Find an item using its ID or its name. */
int findItem(void) {
    int choice;
    int id;
    char searchName[35];
    int i;

    printf("\nSearch item by:\n");
    printf("1. Item ID\n");
    printf("2. Item name\n");
    choice = readInt("Enter your choice: ");

    if (choice == 1) {
        id = readInt("Enter item ID: ");

        for (i = 0; i < itemCount; i++) {
            if (items[i].itemId == id) {
                return i;
            }
        }
    } else if (choice == 2) {
        printf("Enter item name (one word): ");
        scanf("%34s", searchName);
        clearInputBuffer();

        for (i = 0; i < itemCount; i++) {
            if (strcmp(items[i].name, searchName) == 0) {
                return i;
            }
        }
    } else {
        printf("Invalid search choice.\n");
        return -1;
    }

    printf("Item not found.\n");
    return -1;
}

/* Add a new item to the inventory. */
void addItem(void) {
    int id;
    int i;

    if (itemCount >= MAX_ITEMS) {
        printf("Inventory is full. Cannot add more items.\n");
        return;
    }

    id = readInt("Enter item ID: ");

    if (id <= 0) {
        printf("Item ID must be positive.\n");
        return;
    }

    for (i = 0; i < itemCount; i++) {
        if (items[i].itemId == id) {
            printf("This item ID already exists. Duplicate IDs are not allowed.\n");
            return;
        }
    }

    items[itemCount].itemId = id;

    printf("Enter item name (one word): ");
    scanf("%34s", items[itemCount].name);
    clearInputBuffer();

    printf("Enter category (one word): ");
    scanf("%19s", items[itemCount].category);
    clearInputBuffer();

    items[itemCount].stock = readInt("Enter current stock: ");
    items[itemCount].reorderLevel = readInt("Enter reorder level: ");
    items[itemCount].price = readFloat("Enter price per item: ");

    if (items[itemCount].stock < 0 ||
        items[itemCount].reorderLevel < 0 ||
        items[itemCount].price < 0) {
        printf("Stock, reorder level, and price cannot be negative.\n");
        return;
    }

    itemCount++;
    printf("Item added successfully.\n");
}

/* Sell or issue stock without allowing negative stock. */
void sellItem(void) {
    int index;
    int quantity;

    if (itemCount == 0) {
        printf("No items are available in the inventory.\n");
        return;
    }

    index = findItem();

    if (index == -1) {
        return;
    }

    quantity = readInt("Enter quantity to sell/issue: ");

    if (quantity <= 0) {
        printf("Quantity must be greater than zero.\n");
    } else if (quantity > items[index].stock) {
        printf("Not enough stock. Available stock: %d\n",
               items[index].stock);
    } else {
        items[index].stock -= quantity;
        printf("Stock issued successfully. Remaining stock: %d\n",
               items[index].stock);
    }
}

/* Add new stock to an existing item. */
void restockItem(void) {
    int index;
    int quantity;

    if (itemCount == 0) {
        printf("No items are available in the inventory.\n");
        return;
    }

    index = findItem();

    if (index == -1) {
        return;
    }

    quantity = readInt("Enter quantity to restock: ");

    if (quantity <= 0) {
        printf("Restock quantity must be greater than zero.\n");
    } else {
        items[index].stock += quantity;
        printf("Restocking successful. Updated stock: %d\n",
               items[index].stock);
    }
}

/* Display items whose stock is at or below their reorder level. */
void generateReorderReport(void) {
    int i;
    int found = 0;
    int suggestedQuantity;

    printf("\n========== REORDER REPORT ==========\n");

    for (i = 0; i < itemCount; i++) {
        if (items[i].stock <= items[i].reorderLevel) {
            found = 1;
            suggestedQuantity =
                (items[i].reorderLevel * 2) - items[i].stock;

            printf("\nItem ID: %d\n", items[i].itemId);
            printf("Name: %s\n", items[i].name);
            printf("Current stock: %d\n", items[i].stock);
            printf("Reorder level: %d\n", items[i].reorderLevel);
            printf("Suggested restock quantity: %d\n",
                   suggestedQuantity);
        }
    }

    if (!found) {
        printf("No items need restocking.\n");
    }

    printf("====================================\n");
}

/* Calculate the total value of all available stock. */
void calculateInventoryValue(void) {
    int i;
    float totalValue = 0.0f;

    for (i = 0; i < itemCount; i++) {
        totalValue += items[i].stock * items[i].price;
    }

    printf("Total inventory value: Rs. %.2f\n", totalValue);
}

/* Display all items currently stored. */
void displayItems(void) {
    int i;

    if (itemCount == 0) {
        printf("Inventory is empty.\n");
        return;
    }

    printf("\n--------------- INVENTORY ---------------\n");
    printf("%-8s %-15s %-12s %-8s %-10s %-10s\n",
           "ID", "Name", "Category", "Stock", "Reorder", "Price");

    for (i = 0; i < itemCount; i++) {
        printf("%-8d %-15s %-12s %-8d %-10d Rs.%-8.2f\n",
               items[i].itemId,
               items[i].name,
               items[i].category,
               items[i].stock,
               items[i].reorderLevel,
               items[i].price);
    }

    printf("------------------------------------------\n");
}

int main(void) {
    int choice;

    do {
        printf("\n====== INVENTORY STOCK & REORDER ALERT SYSTEM ======\n");
        printf("1. Add new item\n");
        printf("2. Sell / issue stock\n");
        printf("3. Restock item\n");
        printf("4. Search item and display details\n");
        printf("5. Generate reorder report\n");
        printf("6. Calculate total inventory value\n");
        printf("7. Display all items\n");
        printf("8. Exit\n");

        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1:
                addItem();
                break;

            case 2:
                sellItem();
                break;

            case 3:
                restockItem();
                break;

            case 4: {
                int index;

                if (itemCount == 0) {
                    printf("Inventory is empty.\n");
                } else {
                    index = findItem();

                    if (index != -1) {
                        printf("\nItem details:\n");
                        printf("ID: %d\n", items[index].itemId);
                        printf("Name: %s\n", items[index].name);
                        printf("Category: %s\n", items[index].category);
                        printf("Stock: %d\n", items[index].stock);
                        printf("Reorder level: %d\n",
                               items[index].reorderLevel);
                        printf("Price: Rs. %.2f\n", items[index].price);
                    }
                }
                break;
            }

            case 5:
                generateReorderReport();
                break;

            case 6:
                calculateInventoryValue();
                break;

            case 7:
                displayItems();
                break;

            case 8:
                printf("Thank you for using the Inventory System.\n");
                break;

            default:
                printf("Invalid choice. Please select 1 to 8.\n");
        }

    } while (choice != 8);

    return 0;
}
