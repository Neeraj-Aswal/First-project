#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {
    char name[20];
    char phone_no[15];
    char email[20];
    struct node *next;
};

struct node *head = NULL;

void insert();
void delete_contact();
void display();
void searching();
void freelist();
void save_to_file();
void load_from_file();

void insert() {
    struct node *newnode, *temp;
    newnode = (struct node*)malloc(sizeof(struct node));

    printf("Enter name: ");
    fgets(newnode->name, sizeof(newnode->name), stdin);
    newnode->name[strcspn(newnode->name, "\n")] = '\0';

    printf("Enter phone number(must be of 10 digits): ");
    fgets(newnode->phone_no, sizeof(newnode->phone_no), stdin);
    newnode->phone_no[strcspn(newnode->phone_no, "\n")] = '\0';

    printf("Enter email( syntax: user_name@domain_name.com): ");
    fgets(newnode->email, sizeof(newnode->email), stdin);
    newnode->email[strcspn(newnode->email, "\n")] = '\0';

    newnode->next = NULL;

    if (head == NULL) {
        head = newnode;
    } else {
        temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newnode;
    }

    printf("\nContact added successfully!\n");
}

void delete_contact() {
    if (head == NULL) {
        printf("\nNo contacts available to delete.\n");
        return;
    }

    char name[20];
    printf("Enter name of person whose contact to delete: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    struct node *temp = head, *prev = NULL;

    while (temp != NULL && strcmp(temp->name, name) != 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\nContact not found!\n");
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);
    printf("\nContact deleted successfully!\n");
}

void searching() {
    if (head == NULL) {
        printf("\nNo contacts available!\n");
        return;
    }

    char name[20];
    printf("Enter name to search: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    struct node *temp = head;
    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0) {
            printf("\nName: %s\nPhone: %s\nEmail: %s\n", temp->name, temp->phone_no, temp->email);
            return;
        }
        temp = temp->next;
    }
    printf("\nContact not found!\n");
}

void display() {
    if (head == NULL) {
        printf("\nNo contacts to display!\n");
        return;
    }

    struct node *temp = head;
    printf("\n=== Contact List ===\n");
    while (temp != NULL) {
        printf("\nName: %s\nPhone: %s\nEmail: %s\n", temp->name, temp->phone_no, temp->email);
        printf("=====================\n");
        temp = temp->next;
    }
}

void freelist() {
    struct node *temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

void save_to_file() {
    FILE *fp = fopen("contact_details.txt", "w");
    if (fp == NULL) {
        printf("\nError opening file for writing!\n");
        return;
    }

    struct node *temp = head;
    while (temp != NULL) {
        fprintf(fp, "%s,%s,%s\n", temp->name, temp->phone_no, temp->email);
        temp = temp->next;
    }

    fclose(fp);
    printf("\nContacts saved successfully!\n");
}

void load_from_file() {
    FILE *fp = fopen("contact_details.txt", "r");
    if (fp == NULL) return;

    char line[150];
    while (fgets(line, sizeof(line), fp)) {
        struct node *newnode = (struct node*)malloc(sizeof(struct node));
        sscanf(line, "%19[^,],%14[^,],%19[^\n]", newnode->name, newnode->phone_no, newnode->email);
        newnode->next = NULL;

        if (head == NULL)
            head = newnode;
        else {
            struct node *temp = head;
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = newnode;
        }
    }
    fclose(fp);
}

int main() {
    int choice;
    load_from_file();

    while (1) {
        printf("\n==== Contact List Manager ====\n");
        printf("1. Add Contact\n2. Delete Contact\n3. Search Contact\n4. Display Contacts\n5. Save and Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); // clear newline

        switch (choice) {
            case 1: insert(); break;
            case 2: delete_contact(); break;
            case 3: searching(); break;
            case 4: display(); break;
            case 5:
                save_to_file();
                freelist();
                return 0;
            default:
                printf("Enter valid choice!\n");
        }
    }
    return 0;
}
