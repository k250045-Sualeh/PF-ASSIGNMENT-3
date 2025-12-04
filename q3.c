#include <stdio.h>
#include <string.h>

#define NAME 50
#define DESIGNATION 50
#define ID_LEN 10

struct Employee{
    char id[ID_LEN];
    char name[NAME];
    char designation[DESIGNATION];
    float salary;
};

void displayEmployees(struct Employee staff[], int n) {
    printf("%-10s %-20s %-20s %-10s\n", "ID", "Name", "Designation", "Salary");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-10s %-20s %-20s %-10.2f\n", staff[i].id, staff[i].name, staff[i].designation, staff[i].salary);
    }
}

void findHighestSalary(struct Employee staff[], int n){
    int index=0;
    for (int i = 1; i < n; i++) {
        if (staff[i].salary > staff[index].salary) {
            index = i;
        }
    }
    printf("ID: %s\n", staff[index].id);
    printf("Name: %s\n", staff[index].name);
    printf("Designation: %s\n", staff[index].designation);
    printf("Salary: %.2f\n", staff[index].salary);
}

void searchEmployee(struct Employee staff[], int n){
    int choice;
    printf("How do you want to search (1 for Id, 2 for Name): ");
    scanf("%d", &choice);

    if (choice == 1){
        char search_id[ID_LEN];
        printf("Enter ID you want to search: ");
        scanf("%s", search_id);

        for(int i=0;i<n;i++){
            if (strcmp(staff[i].id, search_id) == 0){
                printf("Found! %s (%s), Salary: %.2f\n", staff[i].name, staff[i].designation, staff[i].salary);
                return;
            }
        }
        printf("Employee not found.\n");
    } else if(choice == 2){
        char search_name[NAME];
        printf("Enter the name you want to search: ");
        scanf(" %[^\n]", search_name);

        for(int i=0;i<n;i++){
            if(strcmp(staff[i].name, search_name) == 0){
                printf("Found! ID: %s, %s (%s), Salary: %.2f\n", staff[i].id, staff[i].name, staff[i].designation, staff[i].salary);
                return;
            }
        }
        printf("Employee not found.\n");
    } else{
        printf("Invalid choice\n");
    }
}

void applySalaryBonus(struct Employee staff[], int n, float fix){
    for(int i=0;i<n;i++){
        if(staff[i].salary < fix){
            staff[i].salary *= 1.10;
        }
    }
}

int main(){
    int n;
    printf("How many employees do you want to enter: ");
    scanf("%d", &n);

    struct Employee staff[n];
    
    for(int i=0;i<n;i++){
        printf("\nEnter details of Employee %d\n", i+1);

        printf("ID: ");
        scanf("%s", staff[i].id);

        printf("Name: ");
        scanf(" %[^\n]", staff[i].name);

        printf("Designation: ");
        scanf(" %[^\n]", staff[i].designation);

        printf("Salary: ");
        scanf("%f", &staff[i].salary);
    }

    printf("\n==== Employee Records ====\n");
    displayEmployees(staff, n);

    printf("\n==== Employee With Highest Salary ====\n");
    findHighestSalary(staff, n);

    printf("\n==== Employee Search ====\n");
    searchEmployee(staff, n);

    printf("\nAfter bonus:\n");
    applySalaryBonus(staff, n, 100000);
    displayEmployees(staff, n);

    return 0;
}
