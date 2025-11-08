#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define FILE_NAME "pharmacy.txt"

struct Medicine {
    int id;
    char name[50];
    float price;
    int quantity;
};

struct Medicine meds[MAX];
int count = 0;

/* Function declarations */
void addMedicine();
void displayMedicines();
void deleteMedicine();
void rearrangeMedicines();
void sortMedicines();
void searchMedicine();
void calculateBill();
void saveToFile();
void loadFromFile();
void swap(struct Medicine *a, struct Medicine *b);

/* Add medicine */
void addMedicine() {
    if (count >= MAX) {
        printf("\nInventory full!\n");
        return;
    }
    struct Medicine m;
    m.id = count + 1;
    printf("\nEnter medicine name: ");
    scanf(" %[^\n]", m.name);
    printf("Enter price: ");
    scanf("%f", &m.price);
    printf("Enter quantity: ");
    scanf("%d", &m.quantity);
    meds[count++] = m;
    printf("✅ Medicine added successfully!\n");
}

/* Display all medicines */
void displayMedicines() {
    if (count == 0) {
        printf("\nNo medicines available!\n");
        return;
    }
    printf("\n%-5s %-20s %-10s %-10s\n", "ID", "Name", "Price", "Qty");
    printf("---------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-5d %-20s %-10.2f %-10d\n", meds[i].id, meds[i].name, meds[i].price, meds[i].quantity);
    }
}

/* Delete medicine */
void deleteMedicine() {
    int id;
    printf("\nEnter medicine ID to delete: ");
    scanf("%d", &id);
    if (id < 1 || id > count) {
        printf("❌ Invalid ID!\n");
        return;
    }
    for (int i = id - 1; i < count - 1; i++) {
        meds[i] = meds[i + 1];
        meds[i].id = i + 1;
    }
    count--;
    printf("🗑 Medicine deleted successfully!\n");
}

/* Rearrange (manual reorder) */
void rearrangeMedicines() {
    if (count < 2) {
        printf("\nNot enough medicines to rearrange!\n");
        return;
    }
    int from, to;
    printf("\nEnter current position (ID): ");
    scanf("%d", &from);
    printf("Enter new position: ");
    scanf("%d", &to);
    if (from < 1 || from > count || to < 1 || to > count) {
        printf("❌ Invalid positions!\n");
        return;
    }

    struct Medicine temp = meds[from - 1];
    if (from < to) {
        for (int i = from - 1; i < to - 1; i++) {
            meds[i] = meds[i + 1];
            meds[i].id = i + 1;
        }
    } else {
        for (int i = from - 1; i > to - 1; i--) {
            meds[i] = meds[i - 1];
            meds[i].id = i + 1;
        }
    }
    meds[to - 1] = temp;
    meds[to - 1].id = to;
    printf("🔄 Medicines rearranged successfully!\n");
}

/* Sort medicines alphabetically by name */
void sortMedicines() {
    if (count < 2) {
        printf("\nNot enough medicines to sort!\n");
        return;
    }
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (strcmp(meds[j].name, meds[j + 1].name) > 0) {
                swap(&meds[j], &meds[j + 1]);
            }
        }
    }
    for (int i = 0; i < count; i++)
        meds[i].id = i + 1;

    printf("✅ Medicines sorted by name successfully!\n");
}

/* Search for a medicine by name */
void searchMedicine() {
    if (count == 0) {
        printf("\nNo medicines available!\n");
        return;
    }
    char search[50];
    printf("\nEnter medicine name to search: ");
    scanf(" %[^\n]", search);
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strcasecmp(meds[i].name, search) == 0) {
            printf("\nMedicine found:\n");
            printf("ID: %d\nName: %s\nPrice: %.2f\nQuantity: %d\n", meds[i].id, meds[i].name, meds[i].price, meds[i].quantity);
            found = 1;
            break;
        }
    }
    if (!found) printf("❌ Medicine not found!\n");
}

/* Calculate total bill */
void calculateBill() {
    if (count == 0) {
        printf("\nNo medicines available!\n");
        return;
    }
    char name[50];
    int qty;
    float total = 0;
    printf("\nEnter medicine name to buy: ");
    scanf(" %[^\n]", name);
    printf("Enter quantity: ");
    scanf("%d", &qty);

    for (int i = 0; i < count; i++) {
        if (strcasecmp(meds[i].name, name) == 0) {
            if (qty > meds[i].quantity) {
                printf("❌ Not enough stock!\n");
                return;
            }
            total = meds[i].price * qty;
            meds[i].quantity -= qty;
            printf("\nBill generated:\nMedicine: %s\nQty: %d\nTotal: ₹%.2f\n", meds[i].name, qty, total);
            return;
        }
    }
    printf("❌ Medicine not found!\n");
}

/* Save data to file */
void saveToFile() {
    FILE *fp = fopen(FILE_NAME, "w");
    if (!fp) {
        printf("❌ Error saving file!\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%s,%.2f,%d\n", meds[i].id, meds[i].name, meds[i].price, meds[i].quantity);
    }
    fclose(fp);
    printf("💾 Data saved to file successfully!\n");
}

/* Load data from file */
void loadFromFile() {
    FILE *fp = fopen(FILE_NAME, "r");
    if (!fp) return;  // No file yet
    count = 0;
    while (fscanf(fp, "%d,%[^,],%f,%d\n", &meds[count].id, meds[count].name, &meds[count].price, &meds[count].quantity) == 4) {
        count++;
    }
    fclose(fp);
}

/* Swap helper */
void swap(struct Medicine *a, struct Medicine *b) {
    struct Medicine temp = *a;
    *a = *b;
    *b = temp;
}

/* Main menu */
int main() {
    int choice;
    loadFromFile();
    while (1) {
        printf("\n=== Pharmacy Management System ===\n");
        printf("1. Add Medicine\n");
        printf("2. Display Medicines\n");
        printf("3. Delete Medicine\n");
        printf("4. Rearrange Medicines\n");
        printf("5. Sort Medicines (by Name)\n");
        printf("6. Search Medicine\n");
        printf("7. Calculate Bill\n");
        printf("8. Save to File\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addMedicine(); break;
            case 2: displayMedicines(); break;
            case 3: deleteMedicine(); break;
            case 4: rearrangeMedicines(); break;
            case 5: sortMedicines(); break;
            case 6: searchMedicine(); break;
            case 7: calculateBill(); break;
            case 8: saveToFile(); break;
            case 9:
                saveToFile();
                printf("\n--------------------------------------------\n");
                printf("Existing--\n Your health is our priority — thank you for trusting our pharmacy!\n");
                printf("--------------------------------------------\n");
                exit(0);
            default: printf("❌ Invalid choice! Try again.\n");
        }
    }
    return 0;
}