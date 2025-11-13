
// inventory.c
// Simple Inventory Management System (text-based)
// Author: Rihan Shahazad S F
// Branch: Industrial Engineering, CET Trivandrum

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DB_FILE "inventory.txt"

struct Item {
    int id;
    char name[50];
    int qty;
    float price;
};

void addItem();
void listItems();
void updateItem();
void deleteItem();
int getLastId();

int main() {
    int choice;
    while (1) {
        printf("\n=== Inventory Management ===\n");
        printf("1. Add Item\n");
        printf("2. List Items\n");
        printf("3. Update Item\n");
        printf("4. Delete Item\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: addItem(); break;
            case 2: listItems(); break;
            case 3: updateItem(); break;
            case 4: deleteItem(); break;
            case 5: printf("Exiting...\n"); return 0;
            default: printf("Invalid choice.\n");
        }
    }
}

void addItem() {
    struct Item it;
    FILE *fp = fopen(DB_FILE, "a");
    if (!fp) {
        printf("Error opening file.\n");
        return;
    }

    it.id = getLastId() + 1;
    printf("Enter item name: ");
    fgets(it.name, sizeof(it.name), stdin);
    it.name[strcspn(it.name, "\n")] = 0;
    printf("Enter quantity: ");
    scanf("%d", &it.qty);
    printf("Enter price: ");
    scanf("%f", &it.price);

    fprintf(fp, "%d,%s,%d,%.2f\n", it.id, it.name, it.qty, it.price);
    fclose(fp);
    printf("Item added with ID %d.\n", it.id);
}

void listItems() {
    FILE *fp = fopen(DB_FILE, "r");
    if (!fp) {
        printf("No items found.\n");
        return;
    }
    struct Item it;
    printf("\n%-5s %-20s %-10s %-10s\n", "ID", "Name", "Qty", "Price");
    printf("--------------------------------------------\n");
    while (fscanf(fp, "%d,%49[^,],%d,%f\n", &it.id, it.name, &it.qty, &it.price) == 4) {
        printf("%-5d %-20s %-10d %-10.2f\n", it.id, it.name, it.qty, it.price);
    }
    fclose(fp);
}

void updateItem() {
    FILE *fp = fopen(DB_FILE, "r");
    if (!fp) {
        printf("No records to update.\n");
        return;
    }

    struct Item list[100];
    int count = 0;
    while (fscanf(fp, "%d,%49[^,],%d,%f\n", &list[count].id, list[count].name, &list[count].qty, &list[count].price) == 4)
        count++;
    fclose(fp);

    int id, found = 0;
    printf("Enter item ID to update: ");
    scanf("%d", &id);
    getchar();

    for (int i = 0; i < count; i++) {
        if (list[i].id == id) {
            found = 1;
            printf("Enter new name (press Enter to keep '%s'): ", list[i].name);
            char newName[50];
            fgets(newName, sizeof(newName), stdin);
            if (strcmp(newName, "\n") != 0) {
                newName[strcspn(newName, "\n")] = 0;
                strcpy(list[i].name, newName);
            }
            printf("Enter new qty (-1 to keep %d): ", list[i].qty);
            int q; scanf("%d", &q); getchar();
            if (q >= 0) list[i].qty = q;
            printf("Enter new price (-1 to keep %.2f): ", list[i].price);
            float p; scanf("%f", &p); getchar();
            if (p >= 0) list[i].price = p;
        }
    }

    if (!found) {
        printf("Item ID not found.\n");
        return;
    }

    fp = fopen(DB_FILE, "w");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%s,%d,%.2f\n", list[i].id, list[i].name, list[i].qty, list[i].price);
    }
    fclose(fp);
    printf("Item updated successfully.\n");
}

void deleteItem() {
    FILE *fp = fopen(DB_FILE, "r");
    if (!fp) {
        printf("No records to delete.\n");
        return;
    }

    struct Item list[100];
    int count = 0;
    while (fscanf(fp, "%d,%49[^,],%d,%f\n", &list[count].id, list[count].name, &list[count].qty, &list[count].price) == 4)
        count++;
    fclose(fp);

    int id, found = 0;
    printf("Enter item ID to delete: ");
    scanf("%d", &id);

    FILE *temp = fopen("temp.txt", "w");
    for (int i = 0; i < count; i++) {
        if (list[i].id != id)
            fprintf(temp, "%d,%s,%d,%.2f\n", list[i].id, list[i].name, list[i].qty, list[i].price);
        else
            found = 1;
    }
    fclose(temp);
    remove(DB_FILE);
    rename("temp.txt", DB_FILE);

    if (found)
        printf("Item deleted successfully.\n");
    else
        printf("Item not found.\n");
}

int getLastId() {
    FILE *fp = fopen(DB_FILE, "r");
    if (!fp) return 0;
    struct Item it;
    int id = 0;
    while (fscanf(fp, "%d,%49[^,],%d,%f\n", &it.id, it.name, &it.qty, &it.price) == 4)
        id = it.id;
    fclose(fp);
    return id;
}
