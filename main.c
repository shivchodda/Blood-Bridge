#include <stdio.h>

struct Donor
{
    char name[50];
    int age;
    char bloodGroup[5];
    char city[30];
    char contact[15];
};

void registerDonor(struct Donor *donor)
{
    printf("\n--- Donor Registration ---\n");

    printf("Enter donor name: ");
    scanf(" %49[^\n]", donor->name);

    printf("Enter donor age: ");
    scanf("%d", &donor->age);

    printf("Enter blood group (e.g. A+, B+, O-): ");
    scanf("%4s", donor->bloodGroup);

    printf("Enter donor city: ");
    scanf(" %29[^\n]", donor->city);

    printf("Enter contact number: ");
    scanf("%14s", donor->contact);

    FILE *file = fopen("donors.txt", "a");
    if(file == NULL)
    {
        printf("Error opening donor file!\n");
        return;
    }

    fprintf(file, "%s, %d, %s, %s, %s\n",
        donor->name,
        donor->age,
        donor->bloodGroup,
        donor->bloodGroup,
        donor->contact);

    fclose(file);

    printf("\nDonor registered successfully!\n");
}

int loadDonors(struct Donor donor[], int maxDonors){
    FILE *file;
    file = fopen("donors.txt", "r");
    if(file == NULL){
        return 0;
    }
    int count = 0;
    while(count < maxDonors &&
            fscanf(file, " %49[^,], %d, %4[^,], %29[^,], %14[^\n]",
                donor[count].name,
                donor[count].age,
                donor[count].bloodGroup,
                donor[count].city,
                donor[count].contact) == 5)
    {
        count++;
    }
    fclose(file);
    
    return count;
}

int main()
{
    int choice;

    struct Donor donor[100];
    int donorCount = 0;
    donorCount = loadDonors(donor, 100);
    
    FILE *file;

    do
    {
    printf("====================================\n");
    printf("            BLOOD BRIDGE\n");
    printf("      Blood Donor Finder System\n");
    printf("====================================\n");

    printf("\n1. Register as a Donor\n");
    printf("2. Search Donors by Blood Group\n");
    printf("3. Search Donors by Location\n");
    printf("4. Submit Blood Request\n");
    printf("5. Update Donor Availability\n");
    printf("0. Exit\n");

    printf("\nEnter your choice: ");
    if(scanf("%d", &choice) != 1){
        printf("\nInvalid input! Please enter a number.\n");
        while(getchar() != '\n');
        continue;
    }

    switch(choice)
    {
        case 1:
            if(donorCount < 100){
            registerDonor(&donor[donorCount]);
            donorCount++;
            } else{
                printf("\nDonor storage is full.\n");
            }
            break;

        case 2:
            printf("Blood Group Search Selected\n");
            break;

        case 3:
            printf("Location Search Selected.\n");
            break;

        case 4:
            printf("Blood Request Selected.\n");
            break;

        case 5:
            printf("Update Donor Availability Selected.\n");
            break;

        case 0:
            printf("Thank you for using Blood-Bridge!\n");
            break;

        default:
            printf("Invalid choice. Please try again.\n");
    }
    
    } while(choice != 0);


    return 0;
}