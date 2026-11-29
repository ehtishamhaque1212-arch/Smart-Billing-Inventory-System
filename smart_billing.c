#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 50
#define GST_RATE 18.0f   /* 18% GST */

typedef struct {
    int code;
    char name[NAME_LEN];
    float price;
    int stock;
} Product;

/* Function prototypes */
Product *addProduct(Product *inventory, int *count);
void displayInventory(const Product *inventory, int count);
int findProductIndexByCode(const Product *inventory, int count, int code);
int findProductIndexByName(const Product *inventory, int count, const char *name);
void searchProduct(const Product *inventory, int count);
void updateProduct(Product *inventory, int count);
void generateBill(Product *inventory, int count);
void clearInputBuffer(void);

int main(void) {
    Product *inventory = NULL;
    int count = 0;
    int choice;

    printf("====================================================\n");
    printf("      SMART BILLING & INVENTORY SYSTEM (C)\n");
    printf("====================================================\n");

    do {
        printf("\n--- MAIN MENU ---\n");
        printf("1. Add Product\n");
        printf("2. Display Inventory\n");
        printf("3. Search Product (by Code or Name)\n");
        printf("4. Update Product (Stock / Price)\n");
        printf("5. Generate Customer Bill\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1:
                inventory = addProduct(inventory, &count);
                break;
            case 2:
                displayInventory(inventory, count);
                break;
            case 3:
                searchProduct(inventory, count);
                break;
            case 4:
                updateProduct(inventory, count);
                break;
            case 5:
                generateBill(inventory, count);
                break;
            case 6:
                printf("Exiting system and freeing memory...\n");
                break;
            default:
                printf("Invalid choice! Please select between 1 and 6.\n");
        }
    } while (choice != 6);

    free(inventory);
    inventory = NULL;

    return 0;
}

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard extra characters */
    }
}

Product *addProduct(Product *inventory, int *count) {
    int code, stock;
    float price;
    char name[NAME_LEN];

    printf("\n--- Add New Product ---\n");
    printf("Enter Product Code: ");
    if (scanf("%d", &code) != 1) {
        printf("Invalid product code.\n");
        clearInputBuffer();
        return inventory;
    }
    clearInputBuffer();

    if (findProductIndexByCode(inventory, *count, code) != -1) {
        printf("Error: A product with code %d already exists!\n", code);
        return inventory;
    }

    printf("Enter Product Name: ");
    if (fgets(name, NAME_LEN, stdin) == NULL) {
        printf("Error reading product name.\n");
        return inventory;
    }
    name[strcspn(name, "\n")] = '\0';

    printf("Enter Unit Price: ");
    if (scanf("%f", &price) != 1 || price < 0.0f) {
        printf("Invalid price.\n");
        clearInputBuffer();
        return inventory;
    }

    printf("Enter Initial Stock Quantity: ");
    if (scanf("%d", &stock) != 1 || stock < 0) {
        printf("Invalid stock quantity.\n");
        clearInputBuffer();
        return inventory;
    }
    clearInputBuffer();

    Product *temp = (Product *)realloc(inventory, (*count + 1) * sizeof(Product));
    if (temp == NULL) {
        printf("Memory allocation failed! Could not add product.\n");
        return inventory;
    }

    inventory = temp;
    Product *newProd = inventory + (*count); /* pointer arithmetic */
    newProd->code = code;
    strncpy(newProd->name, name, NAME_LEN - 1);
    newProd->name[NAME_LEN - 1] = '\0';
    newProd->price = price;
    newProd->stock = stock;

    (*count)++;
    printf("Product added successfully!\n");
    return inventory;
}

void displayInventory(const Product *inventory, int count) {
    if (count == 0 || inventory == NULL) {
        printf("\nInventory is currently empty.\n");
        return;
    }

    printf("\n%-8s %-25s %-12s %-10s\n", "Code", "Product Name", "Price", "Stock");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        const Product *p = inventory + i;
        printf("%-8d %-25s %-12.2f %-10d\n", p->code, p->name, p->price, p->stock);
    }
}

int findProductIndexByCode(const Product *inventory, int count, int code) {
    for (int i = 0; i < count; i++) {
        if ((inventory + i)->code == code) {
            return i;
        }
    }
    return -1;
}

int findProductIndexByName(const Product *inventory, int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp((inventory + i)->name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void searchProduct(const Product *inventory, int count) {
    if (count == 0 || inventory == NULL) {
        printf("\nInventory is empty. Nothing to search.\n");
        return;
    }

    int option;
    printf("\nSearch by:\n1. Product Code\n2. Product Name\nEnter choice: ");
    if (scanf("%d", &option) != 1) {
        printf("Invalid input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    int idx = -1;
    if (option == 1) {
        int code;
        printf("Enter Product Code: ");
        if (scanf("%d", &code) == 1) {
            idx = findProductIndexByCode(inventory, count, code);
        }
        clearInputBuffer();
    } else if (option == 2) {
        char name[NAME_LEN];
        printf("Enter Exact Product Name: ");
        if (fgets(name, NAME_LEN, stdin) != NULL) {
            name[strcspn(name, "\n")] = '\0';
            idx = findProductIndexByName(inventory, count, name);
        }
    } else {
        printf("Invalid search option.\n");
        return;
    }

    if (idx != -1) {
        const Product *p = inventory + idx;
        printf("\nProduct Found:\n");
        printf("  Code  : %d\n", p->code);
        printf("  Name  : %s\n", p->name);
        printf("  Price : %.2f\n", p->price);
        printf("  Stock : %d\n", p->stock);
    } else {
        printf("Product not found.\n");
    }
}

void updateProduct(Product *inventory, int count) {
    if (count == 0 || inventory == NULL) {
        printf("\nInventory is empty. Nothing to update.\n");
        return;
    }

    int code;
    printf("\nEnter Product Code to update: ");
    if (scanf("%d", &code) != 1) {
        printf("Invalid input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    int idx = findProductIndexByCode(inventory, count, code);
    if (idx == -1) {
        printf("Product with code %d not found.\n", code);
        return;
    }

    Product *p = inventory + idx;
    int choice;
    printf("Updating '%s' (Current Price: %.2f, Current Stock: %d)\n",
           p->name, p->price, p->stock);
    printf("1. Update Stock (Add / Set)\n");
    printf("2. Update Price\n");
    printf("3. Update Both\n");
    printf("Enter choice: ");
    if (scanf("%d", &choice) != 1) {
        printf("Invalid input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    if (choice == 1 || choice == 3) {
        int newStock;
        printf("Enter new stock quantity: ");
        if (scanf("%d", &newStock) == 1 && newStock >= 0) {
            p->stock = newStock;
        } else {
            printf("Invalid stock value; stock unchanged.\n");
        }
        clearInputBuffer();
    }

    if (choice == 2 || choice == 3) {
        float newPrice;
        printf("Enter new unit price: ");
        if (scanf("%f", &newPrice) == 1 && newPrice >= 0.0f) {
            p->price = newPrice;
        } else {
            printf("Invalid price value; price unchanged.\n");
        }
        clearInputBuffer();
    }

    printf("Product updated successfully!\n");
}

void generateBill(Product *inventory, int count) {
    if (count == 0 || inventory == NULL) {
        printf("\nInventory is empty. Cannot generate bill.\n");
        return;
    }

    typedef struct {
        int code;
        char name[NAME_LEN];
        int qty;
        float unitPrice;
        float lineTotal;
    } BillItem;

    BillItem *cart = NULL;
    int cartCount = 0;
    float subtotal = 0.0f;

    printf("\n--- New Customer Bill ---\n");
    while (1) {
        int code, qty;
        printf("Enter Product Code (or 0 to finish billing): ");
        if (scanf("%d", &code) != 1) {
            printf("Invalid input.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        if (code == 0) {
            break;
        }

        int idx = findProductIndexByCode(inventory, count, code);
        if (idx == -1) {
            printf("Product code %d not found!\n", code);
            continue;
        }

        Product *p = inventory + idx;
        if (p->stock == 0) {
            printf("'%s' is out of stock!\n", p->name);
            continue;
        }

        printf("Enter quantity for '%s' (Available: %d): ", p->name, p->stock);
        if (scanf("%d", &qty) != 1 || qty <= 0) {
            printf("Invalid quantity.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        if (qty > p->stock) {
            printf("Insufficient stock! Only %d units available.\n", p->stock);
            continue;
        }

        BillItem *tempCart = (BillItem *)realloc(cart, (cartCount + 1) * sizeof(BillItem));
        if (tempCart == NULL) {
            printf("Memory error while building bill.\n");
            free(cart);
            return;
        }
        cart = tempCart;

        float lineTotal = p->price * (float)qty;
        cart[cartCount].code = p->code;
        strncpy(cart[cartCount].name, p->name, NAME_LEN - 1);
        cart[cartCount].name[NAME_LEN - 1] = '\0';
        cart[cartCount].qty = qty;
        cart[cartCount].unitPrice = p->price;
        cart[cartCount].lineTotal = lineTotal;
        cartCount++;

        p->stock -= qty; /* Deduct purchased stock */
        subtotal += lineTotal;
        printf("Added %d x %s to bill.\n", qty, p->name);
    }

    if (cartCount == 0) {
        printf("No items added. Bill cancelled.\n");
        free(cart);
        return;
    }

    /* Conditional discount based on subtotal */
    float discountRate = 0.0f;
    if (subtotal >= 5000.0f) {
        discountRate = 15.0f;
    } else if (subtotal >= 2000.0f) {
        discountRate = 10.0f;
    } else if (subtotal >= 1000.0f) {
        discountRate = 5.0f;
    }

    float discountAmount = subtotal * (discountRate / 100.0f);
    float taxableAmount = subtotal - discountAmount;
    float taxAmount = taxableAmount * (GST_RATE / 100.0f);
    float grandTotal = taxableAmount + taxAmount;

    printf("\n============================================================\n");
    printf("                         INVOICE\n");
    printf("============================================================\n");
    printf("%-8s %-22s %-6s %-10s %-10s\n", "Code", "Item", "Qty", "Price", "Total");
    printf("------------------------------------------------------------\n");
    for (int i = 0; i < cartCount; i++) {
        printf("%-8d %-22s %-6d %-10.2f %-10.2f\n",
               cart[i].code, cart[i].name, cart[i].qty,
               cart[i].unitPrice, cart[i].lineTotal);
    }
    printf("------------------------------------------------------------\n");
    printf("Subtotal               : %10.2f\n", subtotal);
    printf("Discount (%.0f%%)        : %10.2f\n", discountRate, discountAmount);
    printf("GST (%.0f%%)             : %10.2f\n", GST_RATE, taxAmount);
    printf("------------------------------------------------------------\n");
    printf("Grand Total            : %10.2f\n", grandTotal);
    printf("============================================================\n");

    free(cart);
}